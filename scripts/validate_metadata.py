#!/usr/bin/env python3

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
KEYBOARD_JSON = ROOT / "source/keyboards/rk/r75/ansi/keyboard.json"
VIA_JSON = ROOT / "layouts/VIA Layout.json"

keyboard = json.loads(KEYBOARD_JSON.read_text())
via = json.loads(VIA_JSON.read_text())

# Pinned QMK defaults the dynamic keymap to four layers. Keep keyboard.json
# free of a redundant layer_count entry so `qmk lint` remains clean.
assert "layer_count" not in keyboard.get("dynamic_keymap", {}), "remove redundant dynamic_keymap.layer_count; pinned QMK defaults to four layers"
assert int(keyboard["usb"]["vid"], 16) == int(via["vendorId"], 16), "VID mismatch"
assert int(keyboard["usb"]["pid"], 16) == int(via["productId"], 16), "PID mismatch"
assert len(keyboard["matrix_pins"]["rows"]) == via["matrix"]["rows"], "matrix row mismatch"
assert len(keyboard["matrix_pins"]["cols"]) == via["matrix"]["cols"], "matrix column mismatch"

print("Metadata validation passed: QMK default 4 VIA layers, matching USB IDs and matrix dimensions.")
