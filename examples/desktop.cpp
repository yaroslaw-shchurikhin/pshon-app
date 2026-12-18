#include <pshon/app/desktop.hpp>

int main() {
    return pshon::app::desktop({"Desktop", [] {
        ImGui::Begin("Desktop");
        bool exit = ImGui::Button("Exit");
        ImGui::End();
        return !exit;
    }});
}
