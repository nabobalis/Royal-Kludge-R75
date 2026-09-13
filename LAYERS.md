# R75 ANSI Layer Reference

The VIA keymap has four firmware layers. Keys not listed below are transparent and fall through to the next active lower layer.

NKRO is enforced on by the firmware and has no key-accessible off/toggle action. SOCD cleaning is enabled at boot and may be toggled at runtime with `Fn` + `T`.

## Layer 0 — Base

Standard ANSI/US Windows layout.

- `Fn`: hold for Layer 1 (Fn)
- Encoder: volume down / volume up
- SOCD cleaner: W/S and A/D use last-input priority
- Caps Lock: the Caps key is amber while host Caps Lock is active
- Scroll Lock: the Delete key is amber while host Scroll Lock is active

## Layer 1 — Fn

Access: hold `Fn`.

| Key | Action |
| --- | --- |
| Esc | Toggle RGB Matrix lighting |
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
| Backspace | Previous RGB Matrix mode |
| Home | Print Screen |
| T | Toggle SOCD cleaning for the current boot session |
| [ | RGB hue down |
| ] | RGB hue up |
| Backslash | Next RGB Matrix mode |
| Page Up | Pause |
| ; | RGB saturation down |
| ' | RGB saturation up |
| Page Down | End |
| N | Toggle Layer 3 (Numpad) |
| Right Alt | Hold Layer 2 (Maintenance) |
| Up | RGB brightness up |
| Left | RGB speed down |
| Down | RGB brightness down |
| Right | RGB speed up |
| Encoder | Media rewind / fast-forward |

RGB lighting state, mode, hue, saturation, brightness, and animation speed are stored in EEPROM and survive power cycles. Clearing EEPROM restores the compiled RGB defaults.

Release W/A/S/D before changing the SOCD setting so the cleaner starts from an unambiguous physical-key state.

## Layer 2 — Maintenance

Access: hold `Fn` + `Right Alt`.

The destructive actions use triple-tap protection.

| Key | Action |
| --- | --- |
| Q, triple tap | Enter the bootloader/reset path |
| Z, triple tap | Clear EEPROM and reset |

## Layer 3 — Numpad

Toggle: hold `Fn`, then press `N`.

The top number row sends keypad keycodes rather than normal number-row keycodes:

| Physical key | Keypad output |
| --- | --- |
| 1–9 | Keypad 1–9 |
| 0 | Keypad 0 |
| - | Keypad Minus |
| = | Keypad Plus |

All other keys remain transparent to the normal layout. Repeat `Fn` + `N` to turn the layer off.

## RGB layer indicators

When a non-base layer is active, unused keys are turned off and only keys with actions on that layer are illuminated.

- Base: Caps is amber while host Caps Lock is active; Delete is amber while host Scroll Lock is active.
- Fn media/system hotkeys are orange; Delete changes to amber while Scroll Lock is active.
- Fn RGB controls, including Esc and Backspace, are cyan.
- `T` is green while SOCD cleaning is enabled and red while it is disabled.
- `N` is green for Numpad toggle.
- `Right Alt` is magenta for Maintenance access.
- Maintenance lights only `Q` red and `Z` purple.
- Numpad number-row keys are green when host Num Lock is on and amber when it is off.
