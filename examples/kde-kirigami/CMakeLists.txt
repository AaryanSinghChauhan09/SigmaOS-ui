# A Kirigami app that follows the SigmaOS theme through SigmaOSWidgets' one call
# (docs/using-kde.md): KDE's desktop Qt Quick Controls style draws its controls with
# SigmaOS::Style, and Kirigami's colors come from the generated KDE color scheme.
#
#   cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/sigmaos-widgets/prefix && cmake --build build
#   build/sigmaos-kirigami-example                      a window, following the desktop
#   build/sigmaos-kirigami-example --snap out.png       render once, offscreen, at 2x

cmake_minimum_required(VERSION 3.21)
project(sigmaos-kirigami-example LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Quick)
find_package(SigmaOSWidgets REQUIRED)

add_executable(sigmaos-kirigami-example main.cpp main.qrc)
target_link_libraries(sigmaos-kirigami-example PRIVATE SigmaOS::Widgets Qt6::Widgets Qt6::Quick)
