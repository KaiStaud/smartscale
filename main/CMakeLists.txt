include("${CMAKE_CURRENT_LIST_DIR}/../scripts/u8g2.cmake")

idf_component_register(
    SRCS "main.cpp"
         "display_drivers/SharpProtocolEncoder.cpp"
         "display_drivers/SharpMemoryLcd.cpp"
         "graphics/U8g2Context.cpp"
         ${U8G2_SOURCES}
    INCLUDE_DIRS "." ${U8G2_INCLUDE_DIRS}
    REQUIRES esp_driver_spi esp_timer
    PRIV_REQUIRES esp_rom
)
target_compile_features(${COMPONENT_LIB} PRIVATE cxx_std_20)
target_compile_definitions(${COMPONENT_LIB} PUBLIC ${U8G2_COMPILE_DEFINITIONS})
