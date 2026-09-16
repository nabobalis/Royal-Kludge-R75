# Royal Kludge R75 ANSI

QMK keyboard definition for the wired ANSI Royal Kludge R75.

- Maintainer: sdk66 / repository maintainers
- Keyboard: Royal Kludge R75 wired ANSI
- Bootloader: WB32 DFU
- USB VID:PID: `342d:e484`

Build the VIA keymap from a QMK checkout containing this keyboard definition:

```sh
qmk compile -j 0 -kb rk/r75/ansi -km via
```

The firmware layer map is documented in the repository-level `LAYERS.md`.

## Bootloader and EEPROM maintenance

The VIA keymap protects destructive actions behind a momentary Maintenance layer and triple-tap actions:

- Hold `Fn` + `Right Alt`, then triple-tap `Q` to enter the reset/bootloader path.
- Hold `Fn` + `Right Alt`, then triple-tap `Z` to clear EEPROM and reset.

The hardware reset switch remains available independently of the keymap. QMK Bootmagic, holding `Esc` while connecting USB, also works but erases EEPROM before entering the bootloader, so VIA remaps and RGB settings are lost.
