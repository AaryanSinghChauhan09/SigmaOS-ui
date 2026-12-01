# SigmaOSWidgets: the SigmaOS UI kit for Qt Widgets and KDE Frameworks apps (docs/using-kde.md).
#
#   cmake -S kde -B build/kde -G Ninja && ninja -C build/kde     (kde/build does this)
#
# Tokens come from libsigmaos-theme (pkg-config sigmaos-theme): `bin/build core` stages it in
# build/ffi, and kde/build points PKG_CONFIG_PATH there. KF6 (KColorScheme, KConfig) is optional:
# with it the one call also keeps KDE's color scheme and Kirigami in step.

cmake_minimum_required(VERSION 3.21)
project(SigmaOSWidgets VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(SIGMAOS_WIDGETS_KF6 "Theme KDE Frameworks (KColorScheme, Kirigami) too, when KF6 is installed" ON)
option(SIGMAOS_WIDGETS_GALLERY "Build the gallery" ON)
option(SIGMAOS_WIDGETS_TESTS "Build the tests" ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Widgets)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SIGMAOS_THEME REQUIRED IMPORTED_TARGET sigmaos-theme)

set(SIGMAOS_HAVE_KF6 OFF)
if(SIGMAOS_WIDGETS_KF6)
  find_package(KF6ColorScheme QUIET)
  find_package(KF6Config QUIET)
  if(KF6ColorScheme_FOUND AND KF6Config_FOUND)
    set(SIGMAOS_HAVE_KF6 ON)
  endif()
endif()
message(STATUS "SigmaOSWidgets: KF6 color scheme integration ${SIGMAOS_HAVE_KF6}")

file(GLOB SIGMAOS_PUBLIC_HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/SigmaOS/*.h)
file(GLOB SIGMAOS_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h
  ${CMAKE_CURRENT_SOURCE_DIR}/src/components/*.cpp ${CMAKE_CURRENT_SOURCE_DIR}/src/components/*.h)

add_library(SigmaOSWidgets SHARED ${SIGMAOS_SOURCES} ${SIGMAOS_PUBLIC_HEADERS})
add_library(SigmaOS::Widgets ALIAS SigmaOSWidgets)
set_target_properties(SigmaOSWidgets PROPERTIES
  VERSION ${PROJECT_VERSION}
  SOVERSION 0
  CXX_VISIBILITY_PRESET hidden
  VISIBILITY_INLINES_HIDDEN ON
  EXPORT_NAME Widgets)
target_compile_definitions(SigmaOSWidgets PRIVATE SIGMAOS_WIDGETS_BUILDING)
target_include_directories(SigmaOSWidgets
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/SigmaOSWidgets>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/components)
target_link_libraries(SigmaOSWidgets PUBLIC Qt6::Core Qt6::Gui Qt6::Widgets PRIVATE PkgConfig::SIGMAOS_THEME)
if(SIGMAOS_HAVE_KF6)
  target_link_libraries(SigmaOSWidgets PRIVATE KF6::ColorScheme KF6::ConfigCore)
  target_compile_definitions(SigmaOSWidgets PRIVATE SIGMAOS_WITH_KF6=1)
endif()

# --- install: the library, headers, a CMake package and pkg-config sigmaos-widgets ---------------
install(TARGETS SigmaOSWidgets EXPORT SigmaOSWidgetsTargets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${SIGMAOS_PUBLIC_HEADERS} DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/SigmaOSWidgets/SigmaOS)
install(EXPORT SigmaOSWidgetsTargets NAMESPACE SigmaOS:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/SigmaOSWidgets)
configure_package_config_file(cmake/SigmaOSWidgetsConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/SigmaOSWidgetsConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/SigmaOSWidgets)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/SigmaOSWidgetsConfigVersion.cmake
  COMPATIBILITY SameMinorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/SigmaOSWidgetsConfig.cmake ${CMAKE_CURRENT_BINARY_DIR}/SigmaOSWidgetsConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/SigmaOSWidgets)
configure_file(cmake/sigmaos-widgets.pc.in ${CMAKE_CURRENT_BINARY_DIR}/sigmaos-widgets.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/sigmaos-widgets.pc DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)

# A package config usable straight from the build tree (find_package with
# SigmaOSWidgets_DIR=build/kde), so examples build against a checkout without installing.
export(EXPORT SigmaOSWidgetsTargets NAMESPACE SigmaOS:: FILE ${CMAKE_CURRENT_BINARY_DIR}/SigmaOSWidgetsTargets.cmake)

# --- the gallery, tests and live-switch test -----------------------------------------------------
if(SIGMAOS_WIDGETS_GALLERY)
  file(GLOB GALLERY_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/gallery/*.cpp ${CMAKE_CURRENT_SOURCE_DIR}/gallery/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/gallery/sections/*.cpp)
  add_executable(sigmaos-widgets-gallery ${GALLERY_SOURCES} gallery/assets.qrc)
  target_include_directories(sigmaos-widgets-gallery PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/gallery)
  target_link_libraries(sigmaos-widgets-gallery PRIVATE SigmaOSWidgets)
  install(TARGETS sigmaos-widgets-gallery RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()

if(SIGMAOS_WIDGETS_TESTS)
  find_package(Qt6 REQUIRED COMPONENTS Test)
  file(GLOB TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/tst_*.cpp)
  add_executable(sigmaos-widgets-tests tests/main.cpp ${TEST_SOURCES})
  target_include_directories(sigmaos-widgets-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests ${CMAKE_CURRENT_SOURCE_DIR}/src/components)
  target_link_libraries(sigmaos-widgets-tests PRIVATE SigmaOSWidgets Qt6::Test)
  target_compile_definitions(sigmaos-widgets-tests PRIVATE SIGMAOS_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

  add_executable(sigmaos-widgets-live-test tests/live.cpp)
  target_link_libraries(sigmaos-widgets-live-test PRIVATE SigmaOSWidgets Qt6::Test)
  if(SIGMAOS_HAVE_KF6)
    target_link_libraries(sigmaos-widgets-live-test PRIVATE KF6::ColorScheme KF6::ConfigCore)
    target_compile_definitions(sigmaos-widgets-live-test PRIVATE SIGMAOS_WITH_KF6=1)
    # Kirigami following the theme through the generated color scheme (needs Qt Quick).
    find_package(Qt6 QUIET COMPONENTS Quick)
    if(TARGET Qt6::Quick)
      add_executable(sigmaos-widgets-kirigami-live-test tests/kirigami-live.cpp)
      target_link_libraries(sigmaos-widgets-kirigami-live-test PRIVATE SigmaOSWidgets Qt6::Quick Qt6::Test)
    endif()
  endif()
endif()
