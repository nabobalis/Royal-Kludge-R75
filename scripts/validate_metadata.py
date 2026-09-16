import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BOARD = ROOT / "source/keyboards/rk/r75/ansi"
KEYBOARD_JSON = BOARD / "keyboard.json"
VIA_JSON = ROOT / "layouts/VIA Layout.json"
KEYMAP_C = BOARD / "keymaps/via/keymap.c"
RGB_KEYS_C = BOARD / "keymaps/via/features/rgb_keys.c"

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

# Each RGB control blinks an LED to confirm a step and to signal a limit. Those
# LED indices are written as bare numbers, so they silently stop matching the
# keys when the keymap moves: the RGB controls were relocated once already and
# the blinks kept lighting the fork's old keys. Recompute the mapping and check.
layout = keyboard["layouts"]["LAYOUT"]["layout"]
fn_layer = re.search(
    r"\[_FN\] = LAYOUT\((.*?)\n    \),", KEYMAP_C.read_text(), re.DOTALL
)
assert fn_layer, "could not find the _FN layer in keymap.c"
fn_keycodes = [
    key.strip()
    for key in fn_layer.group(1).replace("\n", " ").split(",")
    if key.strip()
]
assert len(fn_keycodes) == len(layout), (
    f"_FN has {len(fn_keycodes)} keycodes but LAYOUT has {len(layout)} keys"
)
keycode_at = {tuple(key["matrix"]): fn_keycodes[i] for i, key in enumerate(layout)}
led_keycode = [
    keycode_at[tuple(led["matrix"])] for led in keyboard["rgb_matrix"]["layout"]
]

rgb_keys = RGB_KEYS_C.read_text()
for pair in (
    ("RM_HUEU", "RM_HUED"),
    ("RM_SATU", "RM_SATD"),
    ("RM_VALU", "RM_VALD"),
    ("RM_SPDU", "RM_SPDD"),
):
    for keycode in pair:
        marker = f"case {keycode}:"
        assert marker in rgb_keys, f"{marker} missing from rgb_keys.c"
        block = rgb_keys.split(marker, 1)[1].split("return false;", 1)[0]
        for index in sorted(
            {int(i) for i in re.findall(r"indicator_enqueue\((\d+),", block)}
        ):
            assert led_keycode[index] in pair, (
                f"{keycode} blinks LED {index}, which sits under "
                f"{led_keycode[index]}; expected one of {pair}"
            )

print("RGB control feedback lights the matching keys.")
