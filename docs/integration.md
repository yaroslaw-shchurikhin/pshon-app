# Integration

For development place the checkout in subprojects/pshon-app. After publication put this in
subprojects/pshon-app.wrap and replace HASH with the full verified release commit.

    [wrap-git]
    url = https://github.com/yaroslaw-shchurikhin/pshon-app.git
    revision = HASH

For the pump alone use dependency('pshon-app', fallback : ['pshon-app', 'pshon_app_dep']).
For desktop sessions resolve the host imgui dependency first with the required backends and ABI flags.
Use the following dependency instead of requesting the pump separately.

    app = dependency('pshon-app-imgui', fallback : ['pshon-app', 'pshon_app_imgui_dep'],
                     default_options : ['imgui=enabled'])

Link app into the client. Never link a second ImGui copy. The standalone wrap builds core ImGui
for tests and adds SDL3/OpenGL only for the example. Doctest is test-only.

## SDL3 and OpenGL

Build and run build/desktop with a display and OpenGL 3.2. Check resize, Exit and native close.
See examples/desktop.cpp for window and GL ownership, event routing and swap. For multiple windows
route by window ID, select the session context before processing input and bind the shared GL
context to the target window before preparing frames or releasing GPU resources.

## Win32 and DX11

After creating the HWND, device and immediate context, use this sequence with the backend headers.

    pshon::app::session_t view;
    if (!view.start([](ImGuiIO& io) { io.IniFilename = nullptr; return true; },
                    [&] { return ImGui_ImplWin32_Init(hwnd); },
                    {ImGui_ImplWin32_Shutdown, ImGui_ImplWin32_NewFrame},
                    [&] { return ImGui_ImplDX11_Init(device, immediate); },
                    {ImGui_ImplDX11_Shutdown, ImGui_ImplDX11_NewFrame})) {
        return false;
    }

Forward window messages to ImGui_ImplWin32_WndProcHandler only while the platform is active.
Use MsgWaitForMultipleObjectsEx and PeekMessageW for visible frames. Block in GetMessageW
when hidden. Call prepare_frame, ImGui::NewFrame, draw, ImGui::Render, bind the render target,
call ImGui_ImplDX11_RenderDrawData and present. Suspend before device release and resume with
new pointers after recreation. Stop before destroying the window. Check close, tray reopen,
device loss and exit with workers running.

Keep DPI, fonts, icons, geometry, metadata, diagnostics and updater decisions in the host.
Signal workers and join before releasing resources they access. No SDK services are required.
