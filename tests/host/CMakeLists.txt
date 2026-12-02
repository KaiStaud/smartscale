cmake_minimum_required(VERSION 3.18)
project(smartscale_host_tests LANGUAGES C CXX)

include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
)
FetchContent_MakeAvailable(Catch2)

include("${CMAKE_CURRENT_LIST_DIR}/../../scripts/u8g2.cmake")
add_library(u8g2_host STATIC ${U8G2_SOURCES})
target_compile_definitions(u8g2_host PUBLIC ${U8G2_COMPILE_DEFINITIONS})
target_include_directories(u8g2_host PUBLIC ${U8G2_INCLUDE_DIRS})

enable_testing()

add_executable(framebuffer_test
    framebuffer_view_test.cpp
    fake_display_test.cpp
    u8g2_test.cpp
    sharp_protocol_encoder_test.cpp
    ../../main/display_drivers/FakeDisplay.cpp
    ../../main/graphics/U8g2Context.cpp
    ../../main/display_drivers/SharpProtocolEncoder.cpp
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
