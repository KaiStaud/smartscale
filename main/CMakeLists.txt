idf_component_register(
    SRCS "main.cpp"
         "framebuffer/FramebufferView.cpp"
         "framebuffer/MutableFramebufferView.cpp"
         "display_drivers/SharpProtocolEncoder.cpp"
         "display_drivers/SharpMemoryLcd.cpp"
    INCLUDE_DIRS "."
    REQUIRES esp_driver_spi esp_timer
    PRIV_REQUIRES esp_rom
)
target_compile_features(${COMPONENT_LIB} PRIVATE cxx_std_20)
