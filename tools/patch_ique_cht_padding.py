#!/usr/bin/env python3
#
#   Writes the trailing padding bytes of the compressed ique-cht ROM for matching builds.
#

import os
import sys
from pathlib import Path

rom_path = Path(sys.argv[1])
padding = Path(sys.argv[2]).read_bytes()

with open(rom_path, "r+b") as f:
    f.seek(-len(padding), os.SEEK_END)
    if any(f.read(len(padding))):
        sys.exit("Error: compressed ROM tail is not zero-padded")
    f.seek(-len(padding), os.SEEK_END)
    f.write(padding)
