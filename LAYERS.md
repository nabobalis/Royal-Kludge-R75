# R75 ANSI Layer Reference

The VIA keymap has four firmware layers. Keys not listed below are transparent and fall through to the next active lower layer.

NKRO is enforced on by the firmware and has no key-accessible off/toggle action. SOCD cleaning is toggled with `Fn` + `T` and the setting is remembered across power cycles.

## Layer 0 — Base

Standard ANSI/US Windows layout.

- `Fn`: hold for Layer 1 (Fn)
- Encoder: volume down / volume up
- Encoder press (top-right key): Mute
- SOCD cleaner: W/S and A/D use last-input priority
- Caps Lock: the Caps key goes dark while host Caps Lock is active, and the dedicated Caps Lock LED lights as usual
- Caps Word: the Caps key is white while Caps Word is active

## Layer 1 — Fn

Access: hold `Fn`.

| Key | Action |
| --- | --- |
| Esc | Show or hide RGB effects on the keys |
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
| Delete | Scroll Lock, no indicator since macOS does not report it |
| Caps Lock | Toggle Caps Word |
| Backspace | Previous RGB Matrix mode |
| Home | Print Screen |
| T | Toggle SOCD cleaning, saved to EEPROM |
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

RGB lighting state, mode, hue, saturation, brightness, and animation speed are stored in EEPROM and survive power cycles. Clearing EEPROM restores the compiled RGB defaults: solid British racing green (hue 109, brightness 147 of 255, about a 26% duty under QMK's CIE 1931 curve). Brightness-up goes all the way to 255. Current follows how many LED channels a colour lights: at 255 a pure red, green or blue stays around 300 mA, the default green around 400 mA, and white, which drives all three channels, roughly 700 mA. That is fine on a desktop or laptop port, but on a bus-powered hub, KVM or front-panel header it can show up as flicker or a disconnect loop. Turn it back down if that happens.

`Fn` + `Esc` switches the effect layer off and leaves the indicators lit; it does not disable the RGB matrix. Selecting **All Off** in VIA's Lighting menu does disable the matrix, which also silences the Caps Lock, Scroll Lock and layer indicators. Neither control undoes the other, so if the keys stay dark after `Fn` + `Esc`, check that VIA is not set to **All Off**.

Toggling SOCD releases W/A/S/D and clears the cleaner's record of which keys are held. If you were holding one of those keys, release and press it again to resume movement. Other held keys are unaffected. The setting is written to EEPROM, so it survives unplugging; clearing EEPROM restores it to enabled.

Caps Word capitalises a single word and switches itself off at the next space or punctuation. The Caps key glows white while it is active.

## Layer 2 — Maintenance

Access: hold `Fn` + `Right Alt`.

The destructive actions use triple-tap protection. The three taps must each fall within the tapping term of the previous one, and the action fires shortly after the third tap, or immediately if another key is pressed. One or two taps do nothing and type nothing.

| Key | Action |
| --- | --- |
| Q, triple tap | Enter the bootloader/reset path |
| Z, triple tap | Clear EEPROM and reset |

## Layer 3 — Numpad

Toggle: hold `Fn`, then press `N`.

An embedded keypad sits under the right hand, in the usual three-by-three
arrangement:

| Physical keys | Keypad output |
| --- | --- |
| U, I, O | 7, 8, 9 |
| J, K, L | 4, 5, 6 |
| M, `,`, `.` | 1, 2, 3 |
| Space | 0 |
| `/` | Decimal point |

The number row is untouched and keeps sending ordinary digits. All other keys
remain transparent to the normal layout. Repeat `Fn` + `N` to turn the layer
off; `N` is deliberately left unmapped here so that still works.

Turning the layer on also switches the host's Num Lock on if it was off, because keypad keycodes act as navigation keys otherwise. Num Lock is left on when the layer is turned off.

## RGB layer indicators

When a non-base layer is active, unused keys are turned off and only keys with actions on that layer are illuminated.

- Base: Caps goes dark while host Caps Lock is active. With RGB effects hidden by `Fn` + `Esc` the whole board is already dark, so Caps turns amber instead.
- Fn media/system hotkeys are orange.
- Fn RGB controls, including Esc and Backspace, are cyan.
- `T` is green while SOCD cleaning is enabled and red while it is disabled.
- `Caps Lock` is white for the Caps Word toggle.
- `N` is green for Numpad toggle.
- `Right Alt` is magenta for Maintenance access.
- Maintenance lights only `Q` red and `Z` purple.
- Numpad keypad keys are green when host Num Lock is on and amber when it is off.
