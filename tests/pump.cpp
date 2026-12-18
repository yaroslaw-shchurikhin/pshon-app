#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <pshon/app/app.hpp>
#include <thread>
#include <condition_variable>

TEST_CASE("timeout, drain and quit") {
    int waits = 0, events = 0, frames = 0;
    auto frame = [&] { ++frames; };
    auto poll = [&] { return events < 3; };
    auto dispatch = [&] { ++events; return true; };
    pshon::app::pump_once([&] { ++waits; return false; }, poll, dispatch, frame);
    CHECK(events == 0);
    CHECK(frames == 1);
    pshon::app::pump_once([&] { ++waits; return true; }, poll, dispatch, frame);
    CHECK(events == 3);
    CHECK(frames == 2);
    pshon::app::pump_once([&] { ++waits; return true; }, poll, [] { return false; }, frame);
    CHECK(waits == 3);
    CHECK(frames == 2);
}

TEST_CASE("quit stops a waiting host worker before teardown") {
    std::mutex mutex;
    std::condition_variable_any wake;
    bool stopped = false;
    std::jthread worker([&](std::stop_token token) {
        std::unique_lock lock(mutex);
        wake.wait(lock, token, [] { return false; });
        stopped = token.stop_requested();
    });
    pshon::app::pump_once([] { return true; }, [] { return false; },
                          [&] { worker.request_stop(); return false; }, [] { FAIL("extra frame"); });
    worker.join();
    CHECK(stopped);
}
