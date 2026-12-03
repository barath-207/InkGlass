cmake_minimum_required(VERSION 3.20)
project(inkglass VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets Network)
add_executable(inkglass
  src/main.cpp src/overlaywindow.cpp src/overlaywindow.h
  src/toolbar.cpp src/toolbar.h src/drawingcanvas.cpp src/drawingcanvas.h
  src/instance.cpp src/instance.h
)
target_link_libraries(inkglass PRIVATE Qt6::Widgets Qt6::Network)
target_compile_options(inkglass PRIVATE -Wall -Wextra -Wpedantic)
install(TARGETS inkglass RUNTIME DESTINATION bin)
install(FILES packaging/inkglass.desktop DESTINATION share/applications)
install(FILES packaging/inkglass.svg DESTINATION share/icons/hicolor/scalable/apps)
