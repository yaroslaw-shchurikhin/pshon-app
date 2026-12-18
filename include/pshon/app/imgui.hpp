#pragma once

#include <pshon/app/app.hpp>
#include <imgui.h>

namespace pshon::app {

struct backend_t {
    void (*m_shutdown)();
    void (*m_new_frame)();
};

class session_t {
public:
    session_t() = default;
    session_t(session_t&& other) noexcept;
    ~session_t();

    template<class Configure, class Platform, class Renderer>
    bool start(Configure configure, Platform platform, backend_t platform_ops,
               Renderer renderer, backend_t renderer_ops) noexcept {
        if (m_context || !platform_ops.m_shutdown || !platform_ops.m_new_frame ||
            !renderer_ops.m_shutdown || !renderer_ops.m_new_frame) {
            return false;
        }
        auto* previous = ImGui::GetCurrentContext();
        try {
            IMGUI_CHECKVERSION();
            m_context = ImGui::CreateContext();
            if (m_context) {
                ImGui::SetCurrentContext(m_context);
                auto& io = ImGui::GetIO();
                io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
                if (configure(io) && platform()) {
                    m_platform = platform_ops;
                    m_renderer = renderer_ops;
                    if (resume_renderer(renderer)) {
                        return true;
                    }
                }
            }
        } catch (...) {
        }
        stop();
        ImGui::SetCurrentContext(previous);
        return false;
    }

    template<class Init>
    bool resume_renderer(Init init) noexcept {
        if (!m_context || m_ready || !m_platform.m_shutdown) {
            return false;
        }
        ImGui::SetCurrentContext(m_context);
        try {
            m_ready = init();
        } catch (...) {
            return false;
        }
        return m_ready;
    }

    ImGuiContext* context() const noexcept { return m_context; }
    bool ready() const noexcept { return m_ready; }
    bool prepare_frame() noexcept;
    void suspend_renderer() noexcept;
    void stop() noexcept;

private:
    ImGuiContext* m_context = nullptr;
    backend_t m_platform{};
    backend_t m_renderer{};
    bool m_ready = false;
};

}
