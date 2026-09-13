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

For normal use, download `rk_r75_ansi_via.bin` from the [latest GitHub release](https://github.com/nabobalis/Royal-Kludge-R75/releases/latest). The release also contains `SHA256SUMS.txt` so the downloaded firmware can be verified before flashing.

## Flashing

The board uses the WB32 DFU bootloader. Flash only firmware built for the wired ANSI R75 (`342d:e484`) and keep a known-good recovery image available.

The firmware file produced by this repository is a `.bin` file. Do not flash `firmware/Original Firmware.hex` using the WB32 command below; that file is retained only as a recovery/reference image from the original repository.

### Windows

The recommended command-line method on Windows is [QMK MSYS](https://msys.qmk.fm/). QMK MSYS provides the QMK environment and includes the WB32 DFU flashing utility used by QMK.

1. Install the latest QMK MSYS and open the **QMK MSYS** terminal.
2. Download `rk_r75_ansi_via.bin` from the [latest release](https://github.com/nabobalis/Royal-Kludge-R75/releases/latest).
3. Put the keyboard into WB32 DFU bootloader mode:
   - If this firmware is already installed, hold `Fn` + `Right Alt`, then triple-tap `Q`.
   - Otherwise, use the hardware reset switch on the PCB.
   - QMK Bootmagic can also be used where available by holding `Esc` while connecting the USB cable.
4. Wait for Windows to detect the bootloader, then verify that the WB32 device is visible:

   ```sh
   wb32-dfu-updater_cli -l
   ```

   Do not continue if no DFU-capable device is listed.

5. In QMK MSYS, change to the directory containing the downloaded firmware. For example, if it is in your Windows Downloads folder:

   ```sh
   cd /c/Users/<WindowsUser>/Downloads
   ```

6. Flash the firmware:

   ```sh
   wb32-dfu-updater_cli -t -s 0x08000000 -D rk_r75_ansi_via.bin
   ```

   `0x08000000` is the WB32 firmware flash start address used by QMK. Do not disconnect the keyboard while the firmware is being written.

7. The keyboard will normally return to application mode after flashing. If it remains in DFU mode, try:

   ```sh
   wb32-dfu-updater_cli -R
   ```

   If necessary, unplug and reconnect the USB cable after the flashing operation has completed successfully.

#### Windows driver troubleshooting

If `wb32-dfu-updater_cli -l` does not show the keyboard:

- confirm that the keyboard is actually in bootloader mode;
- reconnect it directly to the computer rather than through a USB hub;
- make sure the QMK/MSYS Windows drivers are installed;
- see QMK's [Windows bootloader driver guide](https://docs.qmk.fm/driver_installation_zadig) and the [WB32 updater project](https://github.com/WestberryTech/wb32-dfu-updater) for WB32-specific driver information.

Do not experiment with different flash addresses if the device is not detected.

### First flash / EEPROM reset

When moving from the older firmware/layout to this cleaned five-layer version, clear EEPROM once after flashing so VIA is initialized from the current layer defaults:

1. Allow the keyboard to boot normally after the new firmware has been flashed.
2. Hold `Fn` + `Right Alt`.
3. Triple-tap `Z`.

This intentionally clears saved VIA remaps and other EEPROM-backed settings and then resets the keyboard.

For later firmware updates, the protected bootloader sequence is `Fn` + `Right Alt`, then triple-tap `Q`.

## Maintenance

This fork includes fixes for QMK callback chaining, RGB indicator queue linkage, RGB indicator bounds, invalid/dead layer references, stale layer definitions, unsafe fallback EEPROM clearing, and outdated VIA custom key labels. Compatibility with the pinned upstream QMK revision is checked by GitHub Actions.

## Credits

Derived from the original Royal Kludge R75 QMK work by `snakkarike` and earlier contributors including `sdk66`, `irfanjmdn`, and `iamdanielv`. Existing source-file copyright and license notices are retained.
