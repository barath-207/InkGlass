# InkGlass

A small, temporary desktop annotation overlay prototype for Fedora KDE Plasma 6.

**Stack:** C++17, Qt 6 Widgets, QPainter, CMake and Ninja.

## Status

InkGlass is an early development preview. It compiles as a native Qt desktop application and includes a transparent drawing surface, four pen colours, stroke-width control, stroke-level erasing, undo, a draggable floating toolbar and single-instance toggle IPC.

**Wayland limitation:** Wayland restricts arbitrary fullscreen overlay positioning and cross-application input capture. Setting Qt window flags does not guarantee that a normal application can draw over, or intercept input from, every other application. This repository does not claim that system-wide annotation has been verified. A supported KDE/KWin integration and real desktop testing are still required.

## Build locally

```bash
sudo dnf install gcc-c++ cmake ninja-build qt6-qtbase-devel
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/inkglass
```

## Toggle

Run the same command repeatedly:

```bash
inkglass --toggle
```

Configure a KDE Custom Shortcut to execute inkglass --toggle.

## Controls

- 1–4: red, blue, green, yellow pens
- E: eraser
- Ctrl+Z: undo
- C: clear
- T: toggle toolbar visibility
- Esc: deactivate

## RPM

The repository builds a Fedora RPM with GitHub Actions. Download the artifact from Actions or the development preview release.

```bash
sudo dnf install ./inkglass-0.1.0-1.fc*.rpm
```

## License

MIT.
