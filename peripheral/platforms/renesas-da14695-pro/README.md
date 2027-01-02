# Renesas DA14695 Development Kit Pro

The loaner box is marked DA14695-00HQDEVKIT-P. Renesas documents this Pro kit with the DA14695-00HQDB-P daughterboard, an MX25U3235F 4 MiB QSPI flash, and 32 MHz and 32.768 kHz crystals. Verify the daughterboard marking before loading. Zephyr v4.4.1's Pro kit definition selects the DA14699, so this platform supplies a minimal DA14695 Pro board for Basic GATT. It uses the common BlueJoule application and the Renesas BLE controller. [Renesas Pro kit hardware](https://lpccs-docs.renesas.com/um-b-090-da1469x_getting_started/DA1469x_The_hardware/DA1469x_The_hardware.html) · [Upstream Pro kit target](https://docs.zephyrproject.org/latest/boards/renesas/da1469x_dk_pro/doc/index.html)

## Build

The local environment uses Zephyr v4.4.1 in `T:/st-zephyr/zephyr`, its west 1.5.0 and Python 3.13.5 environment, and the Arm toolchain in `T:/silabs-zephyr/sdk` (Zephyr SDK 1.0.1, GCC 14.3.0). Set `build.renesas` in `environments.local.json` to those paths. Use `T:/st-zephyr/.venv/Scripts/python.exe` for the build environment.

Use `hal_renesas` at `06282060fa20cbd21d4ebbc7d46a1fc9533fd24e`, the revision pinned by Zephyr. In a workspace that imports the module, run `west blobs fetch hal_renesas`. The local ST workspace's narrow manifest leaves the module out, so the local build uses its [pinned source archive](https://github.com/zephyrproject-rtos/hal_renesas/tree/06282060fa20cbd21d4ebbc7d46a1fc9533fd24e) under `build/renesas-deps/`. Fetch both archives listed in the module's `zephyr/module.yml` to their specified paths under `zephyr/blobs/` and verify their SHA-256 hashes. Zephyr's HCI build checks both archives, including the D/AVE library.

From Git Bash:

```bash
cd /c/Users/bob/work/bluejoule-gatt/peripheral
export ZEPHYR_EXTRA_MODULES="$(pwd -W)/build/renesas-deps/hal"
/c/tools/python/python.exe -B build.py renesas-da14695-pro
```

Extract the HAL into the short `hal` folder shown here. Using the archive's full revision in the folder name exceeded the Windows object path limit.

## Load

The standalone image is `build/renesas-da14695-pro/zephyr/zephyr.bin`. It is linked at external-flash address `0x16002400`. The eZFlashCLI `image_flash` command creates the QSPI boot header and writes the app. The loader then runs `go` to start it. [Zephyr flashing documentation](https://docs.zephyrproject.org/latest/boards/renesas/da1469x_dk_pro/doc/index.html#flashing)

Install `ezFlashCLI==1.0.29` in a Python environment. The bundled J-Link 7.98i failed to read the QSPI flash geometry on this loaner. Programming and boot succeeded with the installed J-Link 9.82 DLL and the same eZFlashCLI release. The local `load.renesas` configuration in both checkouts points to the Python executable and supplies these arguments:

```json
{
  "executable": "C:/Users/bob/work/bluejoule-gatt/peripheral/build/renesas-deps/loader/Scripts/python.exe",
  "arguments": [
    "-B",
    "C:/Users/bob/work/bluejoule-gatt/peripheral/platforms/renesas-da14695-pro/ezflash_jlink.py",
    "T:/segger/JLink_V982/JLink_x64.dll"
  ]
}
```

Connect the motherboard's onboard J-Link and use `build/renesas-deps/loader/Scripts/ezFlashCLI.exe list` to identify its serial. Replace `SERIAL` below and review the dry run before flashing.

```bash
/c/tools/python/python.exe -B load.py renesas-da14695-pro --probe SERIAL --dry-run
/c/tools/python/python.exe -B load.py renesas-da14695-pro --probe SERIAL
```

For Basic GATT hardware verification, use the existing reference central and confirm command `0x04` receives status `0x84`.
