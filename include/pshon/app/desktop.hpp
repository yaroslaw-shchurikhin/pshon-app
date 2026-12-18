#pragma once
#include <pshon/app/imgui.hpp>
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>

#include <functional>
#include <filesystem>
#include <fstream>
namespace pshon::app {
struct desktop_t {
    const char* title;
    std::function<bool()> frame;
    std::filesystem::path state{};
    std::function<bool(SDL_Window*, ImGuiIO&)> setup{};
    std::function<bool(const SDL_Event&)> event{};
    int idle_ms = 100;
};

inline int run(SDL_Window* window, SDL_GLContext gl, const desktop_t& app) {
    pshon::app::session_t session;
    if (!session.start([&](ImGuiIO& io) { io.IniFilename = nullptr; return !app.setup || app.setup(window, io); },
                       [&] { return ImGui_ImplSDL3_InitForOpenGL(window, gl); },
                       {ImGui_ImplSDL3_Shutdown, ImGui_ImplSDL3_NewFrame},
                       [] { return ImGui_ImplOpenGL3_Init("#version 150"); },
                       {ImGui_ImplOpenGL3_Shutdown, ImGui_ImplOpenGL3_NewFrame})) {
        return 1;
    }
    SDL_Event event{};
    bool running = true;
    bool first = true;
    while (running) {
        pshon::app::pump_once(
            [&] { return SDL_WaitEventTimeout(&event, first ? 0 : app.idle_ms); },
            [&] { return SDL_PollEvent(&event); },
            [&] {
                ImGui_ImplSDL3_ProcessEvent(&event);
                running = (!app.event || app.event(event)) && event.type != SDL_EVENT_QUIT && event.type != SDL_EVENT_WINDOW_CLOSE_REQUESTED;
                return running;
            },
            [&] {
                first = false;
                session.prepare_frame();
                ImGui::NewFrame();
                running = app.frame();
                ImGui::Render();
                glClearColor(0.1f, 0.1f, 0.1f, 1);
                glClear(GL_COLOR_BUFFER_BIT);
                ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
                SDL_GL_SwapWindow(window);
            });
    }
    return 0;
}

inline int desktop(const desktop_t& app) {
    if (!app.frame || !app.title || app.idle_ms < 0) return 1;
    SDL_SetAppMetadata(app.title, nullptr, nullptr);
    int result = 1;
    if (SDL_Init(SDL_INIT_VIDEO)) {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
        int w = 800, h = 500, x, y;
        if (!app.state.empty() && (std::ifstream(app.state) >> x >> y) &&
            x >= 320 && y >= 200 && x <= 16384 && y <= 16384) {
            w = x;
            h = y;
        }
        if (auto* window = SDL_CreateWindow(app.title, w, h, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY)) {
            if (auto gl = SDL_GL_CreateContext(window)) {
                try { result = run(window, gl, app); } catch (...) { result = 1; }
                if (!result && !app.state.empty() && SDL_GetWindowSize(window, &w, &h)) {
                    std::ofstream out(app.state);
                    out << w << " " << h;
                    out.close();
                    if (!out) result = 1;
                }
                SDL_GL_DestroyContext(gl);
            }
            SDL_DestroyWindow(window);
        }
    }
    SDL_Quit();
    return result;
}
}
