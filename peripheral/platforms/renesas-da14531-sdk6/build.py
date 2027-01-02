"""Build the native DA14531-00 Basic GATT peripheral with Renesas SDK6."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
import shutil
import struct
import subprocess
import xml.etree.ElementTree as ET


PLATFORM = Path(__file__).resolve().parent
SDK_DEFAULT = Path("T:/Renesas/DA14531-SDK6/DA145xx_SDK/6.0.24.1464")
GCC_DEFAULT = Path("T:/tools-c/gcc-arm/bin")
OUTPUT_DEFAULT = PLATFORM.parents[1] / "build" / "renesas-da14531-sdk6"
IMAGE = "bluejoule_gatt_da14531"
COMMON_FLAGS = [
    "-mcpu=cortex-m0plus", "-mthumb", "-Os", "-g3", "-fsigned-char",
    "-ffunction-sections", "-fdata-sections", "-flto",
]


def sdk_path(base, value):
    return (base / value.replace("\\", "/")).resolve()


def stage_configuration(template, destination):
    config = template / "src" / "config"
    destination.mkdir(parents=True, exist_ok=True)
    for header in config.glob("*.h"):
        shutil.copyfile(header, destination / header.name)

    def edit(name, changes):
        path = destination / name
        content = path.read_text(encoding="utf-8-sig")
        for pattern, replacement in changes:
            content, count = re.subn(pattern, lambda _: replacement, content, flags=re.M)
            if count != 1:
                raise ValueError(f"{name}: expected one match for {pattern}, found {count}")
        path.write_text(content, encoding="utf-8")

    edit("da14531_config_basic.h", [
        (r"^#define CFG_DEVELOPMENT_DEBUG\b[^\n]*$", "#undef CFG_DEVELOPMENT_DEBUG"),
    ])
    edit("user_profiles_config.h", [
        (r"^#define CFG_PRF_DISS\b[^\n]*$", "#undef CFG_PRF_DISS"),
    ])
    edit("user_config.h", [
        (r'^#include "co_bt\.h"$', '#include "co_bt.h"\n#include "bluejoule_uuid.h"'),
        (r"^static const sleep_state_t app_default_sleep_mode = ARCH_SLEEP_OFF;",
         "static const sleep_state_t app_default_sleep_mode = ARCH_EXT_SLEEP_ON;"),
        (r"^    \.intv_min = MS_TO_BLESLOTS\(687\.5\),[^\n]*$", "    .intv_min = 0x0030,"),
        (r"^    \.intv_max = MS_TO_BLESLOTS\(687\.5\),[^\n]*$", "    .intv_max = 0x0030,"),
        (r"^    \.channel_map = ADV_ALL_CHNLS_EN,", "    .channel_map = ADV_CHNL_37_EN,"),
        (r"^#define USER_ADVERTISE_DATA +\(.*\n(?:[^\n]*\\\n)*[^\n]*\)\n",
         "#define USER_ADVERTISE_DATA BJ_SERVICE_AD\n"),
        (r'^#define USER_ADVERTISE_SCAN_RESPONSE_DATA ""$',
         r'#define USER_ADVERTISE_SCAN_RESPONSE_DATA ("\x0f\x09" USER_DEVICE_NAME)'),
        (r'^#define USER_DEVICE_NAME +"DLG-PRPH"$', '#define USER_DEVICE_NAME "BlueJoule-GATT"'),
        (r"^    \.att_cfg = GAPM_MASK_ATT_SVC_CHG_EN,", "    .att_cfg = 0,"),
        (r"^    \.max_txoctets = 251,", "    .max_txoctets = 27,"),
        (r"^    \.max_txtime = 2120,", "    .max_txtime = 328,"),
    ])
    shutil.copyfile(PLATFORM / "src" / "user_callback_config.h",
                    destination / "user_callback_config.h")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, default=SDK_DEFAULT)
    parser.add_argument("--gcc-bin", type=Path, default=GCC_DEFAULT)
    parser.add_argument("--output", type=Path, default=OUTPUT_DEFAULT)
    args = parser.parse_args()
    sdk = args.sdk.resolve()
    gcc_bin = args.gcc_bin.resolve()
    output = args.output.resolve()
    template = sdk / "projects/target_apps/ble_examples/ble_app_peripheral"
    keil = template / "Keil_5"
    manifest = ET.parse(keil / "ble_app_peripheral.uvprojx")
    target = next(t for t in manifest.findall("./Targets/Target")
                  if t.findtext("TargetName") == "DA14531")
    controls = target.find("./TargetOption/TargetArmAds/Cads/VariousControls")
    config = output / "config"
    stage_configuration(template, config)

    sources = {
        "gcc": [
            sdk / "sdk/platform/arch/boot/startup_DA14531.c",
            sdk / "sdk/platform/arch/boot/system_DA14531.c",
            sdk / "sdk/platform/arch/main/hardfault_handler.c",
            sdk / "sdk/platform/arch/main/nmi_handler.c",
        ],
        "bluejoule": sorted((PLATFORM / "src").glob("*.c")),
    }
    sdk_groups = ("sdk_arch", "sdk_driver", "sdk_ble", "sdk_profiles", "sdk_app")
    for group in target.findall("./Groups/Group"):
        name = group.findtext("GroupName")
        if name not in sdk_groups:
            continue
        sources[name] = [
            sdk_path(keil, item.findtext("FilePath"))
            for item in group.findall("./Files/File")
            if item.findtext("FileType") == "1"
            and item.findtext("./FileOption/CommonProperty/IncludeInBuild") != "0"
        ]

    include_dirs = [config, PLATFORM / "src", template / "src/custom_profile"]
    for value in controls.findtext("IncludePath").split(";"):
        path = sdk_path(keil, value)
        if path.is_dir() and template not in path.parents:
            include_dirs.append(path)
    include_flags = [f"-I{path}" for path in include_dirs]
    defines = [f"-D{value}" for value in controls.findtext("Define").split(",") if value]
    forced = [part for name in (
        "da1458x_config_basic.h", "da1458x_config_advanced.h", "user_config.h"
    ) for part in ("-include", str(config / name))]

    def run(tool, *options):
        return subprocess.run(
            [str(gcc_bin / f"arm-none-eabi-{tool}.exe"), *map(str, options)],
            cwd=output, check=True,
        )

    common_sdk = sdk / "sdk/common_project_files"
    script = output / "ldscript_DA14531.lds"
    run("gcc", f"-I{config}", f"-I{common_sdk}", *defines, "-E", "-P", "-c",
        common_sdk / "ldscripts/ldscript_DA14531.lds.S", "-o", script)

    def compile_source(item):
        group, source = item
        obj = f"{group}_{source.name}.o"
        options = ("-std=gnu99", *include_flags, *forced) if source.suffix == ".c" else (
            "-x", "assembler-with-cpp",
        )
        run("gcc", *COMMON_FLAGS, *defines, *options, "-c", source, "-o", obj)
        return obj

    units = [(group, source) for group, paths in sources.items() for source in paths]
    print(f"Building {IMAGE} for DA14531-00 ({len(units)} source files)", flush=True)
    with ThreadPoolExecutor(max_workers=8) as pool:
        objects = list(pool.map(compile_source, units))
    library = sdk / "sdk/platform/system_library/output/Keil_5/da14531.lib"
    run("gcc", *COMMON_FLAGS, "-L", common_sdk / "misc", "-T", script,
        "--specs=nano.specs", "--specs=nosys.specs",
        f"-Wl,--gc-sections,--no-wchar-size-warning,-Map={IMAGE}.map", "-o", f"{IMAGE}.elf",
        *objects, library)
    # The SPI boot ROM expects a Cortex-M vector table at the start of the payload.
    candidate = output / f"{IMAGE}.bin.tmp"
    run("objcopy", "-O", "binary", f"{IMAGE}.elf", candidate)
    payload = candidate.read_bytes()
    stack, reset = struct.unpack_from("<II", payload)
    ram_base = 0x07FC0000
    ram_end = ram_base + 48 * 1024
    if not (ram_base < stack <= ram_end and stack % 8 == 0
            and reset & 1 and ram_base + 0x110 <= (reset & ~1) < ram_base + len(payload)):
        raise ValueError(f"Invalid DA14531 boot vectors: SP={stack:#010x}, reset={reset:#010x}")
    run("objcopy", "-O", "ihex", f"{IMAGE}.elf", f"{IMAGE}.hex")
    candidate.replace(output / f"{IMAGE}.bin")
    run("size", f"{IMAGE}.elf")
    print(f"SPI flash payload: {output / (IMAGE + '.bin')}")


if __name__ == "__main__":
    main()

