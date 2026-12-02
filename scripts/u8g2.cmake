# Shared configuration for the firmware component and the host library.
set(U8G2_SOURCES)
set(U8G2_INCLUDE_DIRS)
# Match the empty definition in the pinned u8g2.h without redefinition warnings.
set(U8G2_COMPILE_DEFINITIONS U8G2_16BIT=)

# ESP-IDF also reads component requirements in script mode. Do not fetch
# dependencies or use CONFIGURE_DEPENDS during that phase.
if(CMAKE_SCRIPT_MODE_FILE)
    return()
endif()

include(FetchContent)
FetchContent_Declare(
    u8g2
    GIT_REPOSITORY https://github.com/olikraus/u8g2.git
    GIT_TAG        8d8be1800732fecaa37c0dd02774396ae18c4ec8
    # This directory has no CMakeLists.txt at the pinned revision. Populate
    # sources only: upstream's component registration conflicts with IDF main.
    SOURCE_SUBDIR csrc
)
FetchContent_MakeAvailable(u8g2)

file(GLOB U8G2_SOURCES CONFIGURE_DEPENDS "${u8g2_SOURCE_DIR}/csrc/*.c")
set(U8G2_INCLUDE_DIRS "${u8g2_SOURCE_DIR}/csrc")
