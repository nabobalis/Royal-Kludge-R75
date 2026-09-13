# R75 ANSI Layer Reference

The VIA keymap has five firmware layers. Keys not listed below are transparent and fall through to the next active lower layer.

NKRO is enforced on by the firmware and has no key-accessible off/toggle action. SOCD cleaning is enabled at boot and may be toggled at runtime from the Config layer.

## Layer 0 — Base

Standard ANSI/US Windows layout.

- `Fn`: hold for Layer 1 (Fn)
- Encoder: volume down / volume up
- SOCD cleaner: W/S and A/D use last-input priority

## Layer 1 — Fn

Access: hold `Fn`.

| Key | Action |
| --- | --- |
| F1 | My Computer |
| F2 | Web Home |
| F3 | Mail |
| F4 | Calculator |
| F5 | Media Select |
| F6 | Media Stop |
| F7 | Previous Track |
| F8 | Play/Pause |
| F9 | Next Track |
| F10 | Mute |
| F11 | Volume Down |
| F12 | Volume Up |
| Delete | Scroll Lock |
| Home | Print Screen |
| Backslash | Next RGB Matrix mode |
| Page Up | Pause |
| Page Down | End |
| Right Shift | Hold Layer 4 (Config) |
| Right Alt | Hold Layer 2 (Maintenance) |
| Up | RGB brightness up |
| Left | RGB speed down |
| Down | RGB brightness down |
| Right | RGB speed up |
| Encoder | Media rewind / fast-forward |

## Layer 2 — Maintenance

Access: hold `Fn` + `Right Alt`.

The destructive actions use triple-tap protection.

| Key | Action |
| --- | --- |
| Q, triple tap | Enter the bootloader/reset path |
| Z, triple tap | Clear EEPROM and reset |

No other maintenance actions are assigned.

## Layer 3 — Numpad

Toggle: hold `Fn` + `Right Shift`, then press `N`.

The top number row sends keypad keycodes rather than normal number-row keycodes:

| Physical key | Keypad output |
| --- | --- |
| 1–9 | Keypad 1–9 |
| 0 | Keypad 0 |
| - | Keypad Minus |
| = | Keypad Plus |

All other keys remain transparent to the normal layout. Repeat `Fn` + `Right Shift` + `N` to turn the layer off.

## Layer 4 — Config

Access: hold `Fn` + `Right Shift`.

| Key | Action |
| --- | --- |
| T | Toggle SOCD cleaning for the current boot session |
| N | Toggle the Numpad layer |

Release W/A/S/D before changing the SOCD setting so the cleaner starts from an unambiguous physical-key state.

NKRO is deliberately not exposed here. The firmware enables it as the QMK host default, repairs an older saved NKRO-off setting at startup, and rejects QMK Magic NKRO-off/toggle keycodes.

## RGB layer indicators

- Fn: orange background; Right Shift and Right Alt are highlighted as sub-layer keys.
- Maintenance: Q is red and Z is purple.
- Numpad: keypad number-row keys are green.
- Config: blue background; T is red and N is green.
