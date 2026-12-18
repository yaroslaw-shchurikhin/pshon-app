# pshon-app 1.0.0

C++20 event pump and optional per-window Dear ImGui lifecycle for macOS, Linux and Windows.
See [integration](docs/integration.md), [API](docs/api.md) and [desktop example](examples/desktop.cpp).

    meson setup build -Dimgui=enabled
    meson test -C build --print-errorlogs

Add -Dexample=true with SDL3 development files and desktop OpenGL to build desktop.

The optional desktop.hpp entry point runs a complete single-window application. Keep the low-level session path for multiple windows or native graphics.
