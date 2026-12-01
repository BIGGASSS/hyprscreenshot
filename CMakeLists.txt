cmake_minimum_required(VERSION 3.19)

file(READ "${CMAKE_SOURCE_DIR}/VERSION" VER_RAW)
string(STRIP ${VER_RAW} HYPRSCREENSHOT_VERSION)

add_compile_definitions(HYPRSCREENSHOT_VERSION="${HYPRSCREENSHOT_VERSION}")

project(
  hyprscreenshot
  VERSION ${HYPRSCREENSHOT_VERSION}
  DESCRIPTION "A screenshot utility for Wayland compositors")


include(CTest)
include(CheckIncludeFile)
include(GNUInstallDirs)

set(PREFIX ${CMAKE_INSTALL_PREFIX})
set(INCLUDE ${CMAKE_INSTALL_FULL_INCLUDEDIR})
set(LIBDIR ${CMAKE_INSTALL_FULL_LIBDIR})

  find_package(PkgConfig REQUIRED)
  pkg_check_modules(
    deps
    REQUIRED
    IMPORTED_TARGET
    libpipewire-0.3
    hyprtoolkit
    pixman-1
    libdrm
    hyprutils>=0.10.2
  )

  set(CMAKE_CXX_STANDARD 23)
  add_compile_options(
    -Wall
    -Wextra
    -Wno-unused-parameter
    -Wno-unused-value
    -Wno-missing-field-initializers
    -Wpedantic)
  set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

  if(CMAKE_BUILD_TYPE MATCHES Debug OR CMAKE_BUILD_TYPE MATCHES DEBUG)
    message(STATUS "Configuring hyprscreenshot in Debug")
    add_compile_definitions(HYPRSCREENSHOT_DEBUG)
  else()
    add_compile_options(-O3)
    message(STATUS "Configuring hyprscreenshot in Release")
  endif()

  file(GLOB_RECURSE SRCFILES CONFIGURE_DEPENDS "src/*.cpp" "include/*.hpp")

  add_executable(hyprscreenshot ${SRCFILES})

  target_link_libraries(hyprscreenshot PkgConfig::deps)

  install(
    FILES contrib/hyprscreenshot.desktop
    DESTINATION "share/applications")

  install(TARGETS hyprscreenshot)
