import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
KEYBOARD_JSON = ROOT / "source/keyboards/rk/r75/ansi/keyboard.json"
VIA_JSON = ROOT / "layouts/VIA Layout.json"

keyboard = json.loads(KEYBOARD_JSON.read_text())
via = json.loads(VIA_JSON.read_text())

# Pinned QMK defaults the dynamic keymap to four layers. Keep keyboard.json
# free of redundant dynamic-keymap metadata so `qmk lint` remains clean.
assert "dynamic_keymap" not in keyboard, (
    "remove redundant dynamic_keymap block; pinned QMK defaults to four layers"
)
assert int(keyboard["usb"]["vid"], 16) == int(via["vendorId"], 16), "VID mismatch"
assert int(keyboard["usb"]["pid"], 16) == int(via["productId"], 16), "PID mismatch"
assert len(keyboard["matrix_pins"]["rows"]) == via["matrix"]["rows"], (
    "matrix row mismatch"
)
assert len(keyboard["matrix_pins"]["cols"]) == via["matrix"]["cols"], (
    "matrix column mismatch"
)

# Every physical key must appear exactly once in the VIA definition, at a matrix
# position the firmware actually scans. A VIA key at a position missing from
# LAYOUT silently edits a switch that can never fire.
kb_positions = {
    f"{key['matrix'][0]},{key['matrix'][1]}"
    for key in keyboard["layouts"]["LAYOUT"]["layout"]
}
via_positions = [
    key.split("\n")[0]
    for row in via["layouts"]["keymap"]
    for key in row
    if isinstance(key, str)
]
assert len(via_positions) == len(set(via_positions)), "duplicate VIA key positions"
assert set(via_positions) == kb_positions, (
    f"VIA/LAYOUT position mismatch: "
    f"only in VIA {sorted(set(via_positions) - kb_positions)}, "
    f"only in keyboard.json {sorted(kb_positions - set(via_positions))}"
)

print(
    "Metadata validation passed: QMK default 4 VIA layers, matching USB IDs, matrix dimensions and key positions."
)
