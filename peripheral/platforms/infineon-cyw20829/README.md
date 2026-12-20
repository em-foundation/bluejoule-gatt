# Infineon CYW920829M2EVK-02

This platform targets the CYW20829B0LKML variant. KitProg3 identified the loaner as B0, silicon ID `0xEB43`, revision `0x21`, with lifecycle `NORMAL_NO_SECURE`. It uses the stock Zephyr target `cyw920829m2evk_02/cyw20829b0lkml` and Infineon's nominal 0 dBm B0 controller firmware. The common Basic GATT application supplies channel 37 connectable advertising and the ordinary GATT transaction. [Zephyr board documentation](https://docs.zephyrproject.org/latest/boards/infineon/cyw920829m2evk_02/doc/index.html)

## Build

System power management is enabled with [the CYW20829 wake patch](smif-wake-ram.patch). On the first image, the sleep wake callback called Zephyr's cycle timer from QSPI before the flash was ready. The patch replaces that timeout with a bounded readiness poll and Infineon's on-chip delay routine. Apply the patch once to the pinned Zephyr checkout before building. Confirm deep sleep on hardware and repeat the Basic GATT transaction before scoring.

The Windows build uses `T:/st-zephyr/zephyr` at Zephyr v4.4.1, the Python 3.13.5 and west 1.5.0 environment in `T:/st-zephyr/.venv`, and the Zephyr SDK 1.0.1 Arm compiler in `T:/silabs-zephyr/sdk`. Set those paths in `build.infineon` in `environments.local.json`. Use the [pinned Infineon HAL](https://github.com/zephyrproject-rtos/hal_infineon/tree/3ae25facf70c296145f6e12aa10b4810d49c2b33). In a west workspace that imports the HAL, run `west blobs fetch hal_infineon`. The local ST workspace omits the HAL, so its separately downloaded module is in `build/infineon-deps/hal`, with the archives listed in its `zephyr/module.yml` under `zephyr/blobs/`. The build verifies the manifest hashes.

```bash
cd /c/Users/bob/work/bluejoule-gatt/peripheral
git -C /t/st-zephyr/zephyr apply "$(pwd -W)/platforms/infineon-cyw20829/smif-wake-ram.patch"
export ZEPHYR_EXTRA_MODULES="$(pwd -W)/build/infineon-deps/hal"
/c/tools/python/python.exe -B build.py infineon-cyw20829
```

The local checkout already has the patch applied. Run the last two lines to rebuild it.

## Flash

Use the merged image in `build/infineon-cyw20829/zephyr/zephyr_merged.hex`. It contains the application and the boot headers for normal, non-secure lifecycle. Connect the kit's micro-USB KitProg3 port. The locally installed programmer is Infineon OpenOCD 5.20.0.5177. The command below uses the loaner's detected KitProg3 serial `0818038900212400`. Use the corresponding serial for another kit. [Infineon OpenOCD release](https://github.com/Infineon/openocd/releases/tag/release-v5.20.0)

```bash
cd /c/Users/bob/work/bluejoule-gatt/peripheral
ocd=./build/infineon-deps/openocd/openocd
support=T:/st-zephyr/zephyr/boards/infineon/cyw920829m2evk_02/support
image=build/infineon-cyw20829/zephyr/zephyr_merged.hex
"$ocd/bin/openocd.exe" -s "$ocd/scripts" -s "$support" \
  -f interface/kitprog3.cfg -c "transport select swd; adapter serial 0818038900212400" \
  -f target/infineon/cyw20829.cfg \
  -c "init; reset init; flash write_image erase $image; reset init; verify_image $image; reset run; shutdown"
```

The board support directory supplies `qspi_config.cfg`, which defines the kit's 1 MiB external flash bank at `0x60000000`. The local workspace lacks the Zephyr `west flash` extension, so the command uses the vendor OpenOCD directly.

In nRF Connect, connect to `BlueJoule-GATT`, discover the service, write `0x04`, read status `0x84`, and disconnect.
