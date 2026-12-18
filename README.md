# pshon-app 1.0.0

C++20 event pump and optional per-window Dear ImGui lifecycle for macOS, Linux and Windows.
See [integration](docs/integration.md), [API](docs/api.md) and [desktop example](examples/desktop.cpp).

    meson setup build -Dimgui=enabled
    meson test -C build --print-errorlogs

Add -Dexample=true with SDL3 development files and desktop OpenGL to build desktop.
