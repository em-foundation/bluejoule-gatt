# ESP32-C6-DevKitC-1-N8

Build target: `esp32c6_devkitc/esp32c6/hpcore`. This platform uses Zephyr's single-image boot path. The common peripheral configuration supplies legacy connectable advertising, disables automatic PHY updates, and leaves SMP disabled. The platform configuration selects the Espressif controller's 0 dBm setting and disables the Zephyr controller's optional PHY settings.

The ESP32-C6 platform requests 30 ms for both advertising interval bounds. The controller still adds the standard BLE advertising delay. The peripheral still attempts to start advertising on its one-second schedule.

The platform overlay keeps the RTC counter enabled and disables the Zephyr standby state. The RTC-only test woke the application at roughly one-second intervals, but the reference central could not connect. The reference central connected again once standby was disabled.

The modem-sleep test keeps standby disabled and uses the main crystal for BLE timing. The pinned ESP32-C6 HAL uses Zephyr's `CONFIG_ESP32_BT_LE_SLEEP_ENABLE` for the controller configuration and the older `CONFIG_BT_LE_SLEEP_ENABLE` name for callback registration. The platform supplies the older definition to the HAL's ESP32-C6 controller source only. This allows the controller to switch the PHY off and back on around radio events. Measure through J5 and confirm the complete reference-central transaction on hardware.

## Build

Use the existing upstream Zephyr v4.4.1 checkout in `T:/st-zephyr/zephyr` (`1f6485eca25431b5ff27ce9a754218c9e559bbbb`), the Python 3.13.5 environment in `T:/st-zephyr/.venv`, and Zephyr SDK 1.0.1 with `riscv64-zephyr-elf` GCC 14.3.0. The existing west workspace manifest lists `hal_espressif` from `https://github.com/zephyrproject-rtos/hal_espressif` at `19f979cfe66bcab09abe3b0b3aa419a664c1606c`, under `modules/hal/espressif`, with `west-commands: west/west-commands.yml`. The workspace needs the matching RF blobs (`west blobs fetch hal_espressif`) and `esptool` 5.7.0 in its Python environment.

For the Windows build, set `build.espressif` in `peripheral/environments.local.json` to the following paths:

```json
{
  "python": "T:/st-zephyr/.venv/Scripts/python.exe",
  "zephyr": "T:/st-zephyr/zephyr",
  "sdk": "T:/silabs-zephyr/sdk"
}
```

From `peripheral/`:

```bash
/c/tools/python/python.exe -B build.py esp32-c6
```

This builds `build/esp32-c6/zephyr/zephyr.bin` for flashing and `build/esp32-c6/zephyr/zephyr.elf` for diagnostics. The modem-sleep build produced a 488,656-byte ESP32-C6 binary with SHA-256 `0fe0774aa933f6013807fc1fe605d2e97fae4cc332264c10119bfd0679cf44d8`. `esptool image-info` verified the image checksum and the 8 MB flash header. The linked firmware includes the controller's PHY sleep and wakeup callbacks.

## Flash

Connect the board's USB-to-UART port and use its Windows COM number in place of `COM7`. From the same `peripheral/` directory:

```bash
export ZEPHYR_BASE='T:/st-zephyr/zephyr'
export PATH="/t/st-zephyr/.venv/Scripts:$PATH"
/t/st-zephyr/.venv/Scripts/python.exe -m west flash \
  --no-rebuild -d build/esp32-c6 -r esp32 --esp-device COM7
```

Use the fixed BlueJoule reference central to check advertising, connection, service and characteristic discovery, command `0x04`, status `0x84`, and normal disconnection. Functional and RF validation require the physical board.

To flash the preceding standby-disabled image that connected successfully, append `--bin-file build/esp32-c6-recovery.bin` to the same flash command. That saved local image has SHA-256 `3e69fff59c192a8b57a79305f8ad2e3f8591497097a57773a97641b4812e244c`.
