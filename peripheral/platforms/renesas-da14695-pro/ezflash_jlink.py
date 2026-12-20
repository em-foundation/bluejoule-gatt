"""Run eZFlashCLI with an explicitly selected J-Link DLL."""
import sys
from ctypes import create_string_buffer
from pathlib import Path

from ezFlashCLI.cli import main
from ezFlashCLI.ezFlash.pyjlink import pyjlink


if __name__ == "__main__":
    if len(sys.argv) < 3:
        sys.exit("Usage: ezflash_jlink.py JLINK_DLL EZFLASHCLI_ARGUMENTS")

    library = Path(sys.argv.pop(1)).resolve()
    if not library.is_file():
        sys.exit(f"J-Link DLL not found: {library}")

    original_init = pyjlink.init

    def init_with_selected_library(self):
        self.library = str(library)
        original_init(self)
        error = create_string_buffer(256)
        result = self.jl.JLINKARM_ExecCommand(b"DisableAutoUpdateFW", error, len(error))
        if result != 0:
            raise RuntimeError(f"Could not disable automatic J-Link firmware update: {error.value!r}")

    pyjlink.init = init_with_selected_library
    main()
