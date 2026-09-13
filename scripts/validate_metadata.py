#!/usr/bin/env python3

import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
KEYBOARD_JSON = ROOT / "source/keyboards/rk/r75/ansi/keyboard.json"
VIA_JSON = ROOT / "layouts/VIA Layout.json"
VIA_CONFIG = ROOT / "source/keyboards/rk/r75/ansi/keymaps/via/config.h"

keyboard = json.loads(KEYBOARD_JSON.read_text())
via = json.loads(VIA_JSON.read_text())
config = VIA_CONFIG.read_text()

layer_match = re.search(r"^#define DYNAMIC_KEYMAP_LAYER_COUNT\s+(\d+)$", config, re.MULTILINE)
assert layer_match, "VIA layer-count override is missing"
assert int(layer_match.group(1)) == 4, "VIA must expose exactly four layers"

assert int(keyboard["usb"]["vid"], 16) == int(via["vendorId"], 16), "VID mismatch"
assert int(keyboard["usb"]["pid"], 16) == int(via["productId"], 16), "PID mismatch"
assert len(keyboard["matrix_pins"]["rows"]) == via["matrix"]["rows"], "matrix row mismatch"
assert len(keyboard["matrix_pins"]["cols"]) == via["matrix"]["cols"], "matrix column mismatch"

print("Metadata validation passed: 4 VIA layers, matching USB IDs and matrix dimensions.")
