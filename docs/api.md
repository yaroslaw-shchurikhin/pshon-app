# API

Use namespace pshon::app on the UI thread. Keep callbacks synchronous and non-reentrant.

## app.hpp

pump_once(wait_first, poll, dispatch, frame) calls wait_first once. Return true with an event
in host storage or false on timeout. After each event dispatch returns true to continue polling
or false to end the iteration immediately. poll returns true with the next event.
After timeout or queue exhaustion frame runs once. Guard rendering if a message closed the window.
The host owns wait errors, deadlines, wakeups and the outer loop. Use nonthrowing callbacks.

## imgui.hpp

Create one move-constructible session_t per window. start(configure, platform, platform_ops,
renderer, renderer_ops) creates and selects a context with keyboard navigation. configure(ImGuiIO&),
platform() and renderer() return bool in that order. Supply backend_t {shutdown, new_frame}
with nonthrowing functions for each backend. Failed initializers must undo their own partial work.
A false result or exception rolls back completed stages and restores the previous context.
A second start or missing operation returns false. Success leaves context() current.
Keep borrowed ImGui strings and native resources alive through stop().

prepare_frame() selects the context and calls renderer then platform NewFrame. It returns false
when ready() is false. Call ImGui::NewFrame yourself after any input adjustments. Render and present
in host code. suspend_renderer() shuts down only the renderer. resume_renderer(init) returns false
unless suspended and initialization succeeds. Retry after failure. context() remains valid throughout.
stop() shuts down renderer then platform and destroys the context. Repeated stop is safe.
Destruction calls stop. Make the correct graphics context current first. Never destroy the borrowed context.

desktop.hpp requires pshon-app-imgui with SDL3/OpenGL3 ImGui backends and GL linked by the host. Call desktop({title, frame}) on the main thread with exclusive SDL ownership. Return false from frame to exit. Optional state stores window size. setup(window, io) configures fonts or icon before backend startup. event returns false to quit. idle_ms bounds event waits. Poll tasks in frame. Return code 1 indicates startup, frame or state failure. See examples/desktop.cpp.
