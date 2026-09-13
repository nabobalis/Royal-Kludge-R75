# Royal Kludge R75 ANSI QMK Firmware

Custom QMK firmware for the wired ANSI Royal Kludge R75.

This repository supports the ANSI/US layout only. ISO variants and OpenRGB/SignalRGB integrations have been removed to keep the source and build chain smaller and easier to maintain.

## Features

- QMK firmware
- VIA support
- ANSI/US layout
- Rotary encoder support
- NKRO enforced on with no key-accessible off/toggle action
- Standard QMK RGB Matrix effects
- SOCD cleaning for W/S and A/D using last-input priority
- Protected bootloader reset and EEPROM clear actions

USB VID:PID: `342d:e484`.

## Layers

The firmware uses five defined layers: Base, Fn, Maintenance, Numpad, and Config.

See [`LAYERS.md`](LAYERS.md) for the exact key assignments and access combinations.

## Source

The QMK keyboard definition is under:

`source/keyboards/rk/r75/ansi`

The VIA layout definition is:

`layouts/VIA Layout.json`

`firmware/Original Firmware.hex` is retained as a recovery/reference image from the original repository.

## Building

GitHub Actions builds against a pinned commit of the official `qmk/qmk_firmware` repository.

The firmware target is:

```sh
qmk compile -j 0 -kb rk/r75/ansi -km via
```

The QMK commit and GitHub Actions revisions are pinned in `.github/workflows/build.yml` and `.github/workflows/release.yml` so updates are explicit and reviewable.

## Releases

Push a tag beginning with `v`, such as `v0.1.0`, to build the firmware and create a GitHub release with SHA-256 checksums.

## Flashing

The board uses the WB32 DFU bootloader. Flash only firmware built for the wired ANSI R75 (`342d:e484`) and keep a known-good recovery image available.

When moving from the older firmware/layout to this cleaned five-layer version, clear EEPROM once after flashing so VIA is initialized from the current layer defaults. The protected key sequence is `Fn` + `Right Alt`, then triple-tap `Z`. This intentionally clears saved VIA remaps and other EEPROM-backed settings.

## Maintenance

This fork includes fixes for QMK callback chaining, RGB indicator queue linkage, RGB indicator bounds, invalid/dead layer references, stale layer definitions, unsafe fallback EEPROM clearing, and outdated VIA custom key labels. Compatibility with the pinned upstream QMK revision is checked by GitHub Actions.

## Credits

Derived from the original Royal Kludge R75 QMK work by `snakkarike` and earlier contributors including `sdk66`, `irfanjmdn`, and `iamdanielv`. Existing source-file copyright and license notices are retained.
