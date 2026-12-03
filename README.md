# InkGlass

A tiny, temporary desktop annotation overlay for Fedora KDE Plasma 6.

**Stack:** C++17, Qt 6 Widgets, QPainter, CMake and Ninja.

## Current implementation status

This repository contains an initial native Qt implementation and Fedora RPM packaging scaffold. It is an early development build, not yet a verified Wayland-ready release.

Wayland deliberately restricts applications from arbitrarily positioning fullscreen overlays and globally capturing input. Qt window flags alone cannot guarantee system-wide drawing/input interception. The present implementation uses a transparent Qt top-level window and captures input only when the compositor gives it focus. A KDE/KWin-supported solution for persistent global activation and cross-application input capture still needs implementation and testing.

## Build locally

```bash
sudo dnf install gcc-c++ cmake ninja-build qt6-qtbase-devel
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/inkglass
```

## Toggle an existing instance

```bash
./build/inkglass --toggle
```

Configure a KDE Custom Shortcut to run `inkglass --toggle` after installation.

## Current controls

- 1–4: select red, blue, green, yellow pens
- E: eraser mode (initial basic implementation)
- Ctrl+Z: undo
- C: clear
- Esc: deactivate
- Toolbar: pen selection, width, undo, clear, hide, close

## Package

RPM packaging is provided under `packaging/inkglass.spec`. CI builds the RPM in Fedora.

## Roadmap

- Implement and test a supported KWin/Wayland overlay and input integration.
- Add robust eraser semantics and toolbar auto-positioning on all outputs.
- Add GUI tests and tablet pressure verification on actual hardware.
- Publish a tested release only after a Fedora KDE Wayland smoke test.

## License

MIT.
