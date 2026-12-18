#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <pshon/app/imgui.hpp>
#include <string>
#include <utility>

namespace {
std::string trace;
constexpr pshon::app::backend_t platform{[] { trace += 'P'; }, [] { trace += 'p'; }};
constexpr pshon::app::backend_t renderer{[] { trace += 'R'; }, [] { trace += 'r'; }};
bool configure(ImGuiIO& io) {
    io.IniFilename = nullptr;
    return (io.ConfigFlags & ImGuiConfigFlags_NavEnableKeyboard) != 0;
}
bool ok() { return true; }
bool fail() { return false; }
}

TEST_CASE("rollback and repeated startup preserve another window") {
    trace.clear();
    pshon::app::session_t main_window, child;
    REQUIRE(main_window.start(configure, ok, platform, ok, renderer));
    CHECK_FALSE(child.start(configure, ok, {}, ok, renderer));
    CHECK_FALSE(child.start([](ImGuiIO&) { return false; }, ok, platform, ok, renderer));
    CHECK_FALSE(child.start(configure, fail, platform, ok, renderer));
    CHECK(trace.empty());
    CHECK_FALSE(child.start(configure, ok, platform, fail, renderer));
    CHECK(trace == "P");
    CHECK(ImGui::GetCurrentContext() == main_window.context());
    CHECK_FALSE(child.prepare_frame());
    for (int i = 0; i < 10; ++i) {
        trace.clear();
        REQUIRE(child.start(configure, ok, platform, ok, renderer));
        CHECK_FALSE(child.start(configure, ok, platform, ok, renderer));
        child.suspend_renderer();
        CHECK_FALSE(child.resume_renderer(fail));
        CHECK_FALSE(child.ready());
        REQUIRE(child.resume_renderer(ok));
        CHECK(child.prepare_frame());
        CHECK(trace == "Rrp");
        REQUIRE(main_window.prepare_frame());
        child.stop();
        child.stop();
        CHECK(trace == "RrprpRP");
        CHECK(ImGui::GetCurrentContext() == main_window.context());
    }
    trace.clear();
    {
        auto moved = std::move(main_window);
        CHECK_FALSE(main_window.ready());
        CHECK(moved.ready());
    }
    CHECK(trace == "RP");
    CHECK(ImGui::GetCurrentContext() == nullptr);
}
