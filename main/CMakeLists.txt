set(U8G2_SOURCES)
set(U8G2_INCLUDE_DIRS ".")

# ESP-IDF evaluates component CMakeLists.txt once in script mode to collect
# component requirements. FetchContent is not available in that phase.
if(NOT CMAKE_SCRIPT_MODE_FILE)
    include(FetchContent)

    FetchContent_Declare(
        u8g2
        GIT_REPOSITORY https://github.com/olikraus/u8g2.git
        GIT_TAG        8d8be1800732fecaa37c0dd02774396ae18c4ec8
    )

    # Only populate the source tree. Do not add u8g2's own CMake project:
    # it defines a target named "main", which collides with ESP-IDF's main
    # component target.
    FetchContent_GetProperties(u8g2)
    if(NOT u8g2_POPULATED)
        FetchContent_MakeAvailable(u8g2)
    endif()
    file(GLOB U8G2_SOURCES CONFIGURE_DEPENDS
         "${u8g2_SOURCE_DIR}/csrc/*.c")
    list(APPEND U8G2_INCLUDE_DIRS "${u8g2_SOURCE_DIR}/csrc")
endif()

idf_component_register(
    SRCS "main.cpp"
         "framebuffer/FramebufferView.cpp"
         "framebuffer/MutableFramebufferView.cpp"
         "display_drivers/SharpProtocolEncoder.cpp"
         "display_drivers/SharpMemoryLcd.cpp"
         "graphics/U8g2Context.cpp"
         ${U8G2_SOURCES}
    INCLUDE_DIRS ${U8G2_INCLUDE_DIRS}
    REQUIRES esp_driver_spi esp_timer
    PRIV_REQUIRES esp_rom
)
target_compile_features(${COMPONENT_LIB} PRIVATE cxx_std_20)
