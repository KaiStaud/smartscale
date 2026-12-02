cmake_minimum_required(VERSION 3.16)
project(smartscale_host_tests LANGUAGES C CXX)

include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
)
FetchContent_MakeAvailable(Catch2)

FetchContent_Declare(
    u8g2
    GIT_REPOSITORY https://github.com/olikraus/u8g2.git
    GIT_TAG        8d8be1800732fecaa37c0dd02774396ae18c4ec8
    SOURCE_SUBDIR csrc
)
FetchContent_MakeAvailable(u8g2)

file(GLOB U8G2_SOURCES CONFIGURE_DEPENDS
    "${u8g2_SOURCE_DIR}/csrc/*.c"
)
add_library(u8g2_host STATIC ${U8G2_SOURCES})
target_compile_definitions(u8g2_host PUBLIC U8G2_16BIT)
target_include_directories(u8g2_host PUBLIC ${u8g2_SOURCE_DIR}/csrc)

enable_testing()

add_executable(framebuffer_test
    framebuffer_view_test.cpp
    fake_display_test.cpp
    u8g2_test.cpp
    ../../main/display_drivers/FakeDisplay.cpp
    ../../main/graphics/U8g2Context.cpp
)
target_include_directories(framebuffer_test PRIVATE ../../main)
target_compile_features(framebuffer_test PRIVATE cxx_std_20)

target_link_libraries(framebuffer_test PRIVATE Catch2::Catch2WithMain u8g2_host)

list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
include(Catch)
catch_discover_tests(framebuffer_test)

find_package(SDL2 REQUIRED CONFIG)
add_library(u8g2_sdl STATIC u8g2_sdl_400x240.c)
target_link_libraries(u8g2_sdl PUBLIC u8g2_host SDL2::SDL2)
target_include_directories(u8g2_sdl PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(u8g2_sdl PRIVATE c_std_99)

add_executable(host_simulation simulation.c)
target_link_libraries(host_simulation PRIVATE u8g2_sdl)

add_executable(sdl_backend_test sdl_backend_test.cpp)
target_link_libraries(sdl_backend_test PRIVATE Catch2::Catch2WithMain u8g2_sdl)
target_compile_features(sdl_backend_test PRIVATE cxx_std_20)
add_test(NAME sdl_backend_test COMMAND sdl_backend_test)
set_tests_properties(sdl_backend_test PROPERTIES ENVIRONMENT "SDL_VIDEODRIVER=dummy")
