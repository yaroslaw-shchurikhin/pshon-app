#include <pshon/app/imgui.hpp>
#include <utility>

namespace pshon::app {

session_t::session_t(session_t&& other) noexcept
    : m_context(std::exchange(other.m_context, nullptr)), m_platform(other.m_platform),
      m_renderer(other.m_renderer), m_ready(std::exchange(other.m_ready, false)) {}

session_t::~session_t() {
    stop();
}

bool session_t::prepare_frame() noexcept {
    if (!m_ready) {
        return false;
    }
    ImGui::SetCurrentContext(m_context);
    m_renderer.m_new_frame();
    m_platform.m_new_frame();
    return true;
}

void session_t::suspend_renderer() noexcept {
    if (m_ready) {
        ImGui::SetCurrentContext(m_context);
        m_renderer.m_shutdown();
        m_ready = false;
    }
}

void session_t::stop() noexcept {
    if (!m_context) {
        return;
    }
    auto* previous = ImGui::GetCurrentContext();
    ImGui::SetCurrentContext(m_context);
    suspend_renderer();
    if (m_platform.m_shutdown) {
        m_platform.m_shutdown();
    }
    m_platform = {};
    ImGui::DestroyContext(m_context);
    if (previous != m_context) {
        ImGui::SetCurrentContext(previous);
    }
    m_context = nullptr;
}

}
