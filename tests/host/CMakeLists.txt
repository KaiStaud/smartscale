cmake_minimum_required(VERSION 3.16)
project(smartscale_host_tests LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
)
FetchContent_MakeAvailable(Catch2)
enable_testing()

add_executable(framebuffer_test
    framebuffer_view_test.cpp
    fake_display_test.cpp
    sharp_protocol_encoder_test.cpp
    ../../main/display_drivers/SharpProtocolEncoder.cpp
    ../../main/framebuffer/FramebufferView.cpp
    ../../main/framebuffer/MutableFramebufferView.cpp
    ../../main/display_drivers/FakeDisplay.cpp
)
target_include_directories(framebuffer_test PRIVATE ../../main)
target_compile_features(framebuffer_test PRIVATE cxx_std_20)

target_link_libraries(framebuffer_test PRIVATE Catch2::Catch2WithMain)

list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
include(Catch)
catch_discover_tests(framebuffer_test)
