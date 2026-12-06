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
    hyprtoolkit>=0.8.0
    pixman-1
    libdrm
    cairo
    xkbcommon
    libpng
    hyprutils>=0.14.3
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
    set(BUILD_TESTING ON)
  else()
    add_compile_options(-O3)
    message(STATUS "Configuring hyprscreenshot in Release")
    set(BUILD_TESTING OFF)
  endif()

  file(GLOB_RECURSE SRCFILES CONFIGURE_DEPENDS "src/*.cpp" "include/*.hpp")

  add_executable(hyprscreenshot ${SRCFILES})

  target_link_libraries(hyprscreenshot PkgConfig::deps)

  # Tests
  if(BUILD_TESTING)
    enable_testing()

    find_package(GTest CONFIG REQUIRED)
    include(GoogleTest)

    file(GLOB_RECURSE TESTFILES CONFIGURE_DEPENDS "tests/*.cpp")
    list(FILTER SRCFILES EXCLUDE REGEX "src/main.cpp$")

    add_executable(hyprscreenshot_tests ${TESTFILES} ${SRCFILES})
    target_include_directories(hyprscreenshot_tests PRIVATE "./src")
    target_link_libraries(hyprscreenshot_tests PRIVATE GTest::gtest_main PkgConfig::deps)

    gtest_discover_tests(hyprscreenshot_tests)
  endif()

  install(
    FILES contrib/hyprscreenshot.desktop
    DESTINATION "share/applications")

  install(TARGETS hyprscreenshot)
