target_sources(app PRIVATE ${PLATFORM_DIR}/advertising.c)
zephyr_ld_options(-Wl,--wrap=bt_le_adv_start)

if(CONFIG_ESP32_BT_LE_SLEEP_ENABLE)
  # The pinned ESP32-C6 HAL still uses the ESP-IDF name for callback registration.
  set_property(SOURCE
    "${ZEPHYR_HAL_ESPRESSIF_MODULE_DIR}/components/bt/controller/esp32c6/bt.c"
    TARGET_DIRECTORY zephyr APPEND PROPERTY COMPILE_DEFINITIONS CONFIG_BT_LE_SLEEP_ENABLE=1
  )
endif()
