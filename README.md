# Royal Kludge R75 ANSI QMK Firmware

Custom QMK firmware for the wired ANSI Royal Kludge R75.

This repository supports the ANSI/US layout only. ISO variants and OpenRGB/SignalRGB integrations have been removed to keep the source and build chain smaller and easier to maintain.

## Features

- QMK firmware
- VIA support
- ANSI/US layout
- Rotary encoder support
- NKRO enforced on with no key-accessible off/toggle action
- Standard QMK RGB Matrix effects, defaulting to British racing green, with per-layer key highlighting
- LEDs driven over SPI rather than bitbang, which keeps QMK's millisecond timebase accurate
- SOCD cleaning for W/S and A/D using last-input priority, remembered across power cycles
- Caps Word on `Fn` + `Caps Lock`
- Embedded numpad under the right hand that switches the host's Num Lock on with it
- Protected bootloader reset and EEPROM clear actions

USB VID:PID: `342d:e484`.

## Layers

The firmware uses four defined layers: Base, Fn, Maintenance, and Numpad.

See [`LAYERS.md`](LAYERS.md) for the exact key assignments and access combinations.

Caps Lock is shown by unlighting its own key rather than colouring it, alongside the keyboard's dedicated Caps Lock LED. There is no Scroll Lock indicator, because macOS never reports that state.

## Source

The QMK keyboard definition is under:

`source/keyboards/rk/r75/ansi`

The VIA keyboard definition is:

`layouts/VIA Layout.json`

Release builds copy that definition to the simpler filename `rk_r75_ansi_via.json`.

`firmware/Original Firmware.hex` is the stock Royal Kludge image inherited from the original repository, kept so the keyboard can be returned to factory behaviour. See [Flashing](#flashing).

## Building

GitHub Actions builds against a pinned commit of the official `qmk/qmk_firmware` repository.

The firmware target is:

```sh
qmk compile -j 0 -kb rk/r75/ansi -km via
```

The QMK commit and GitHub Actions revisions are pinned in `.github/workflows/build.yml` and `.github/workflows/release.yml` so updates are explicit and reviewable.

## Releases

Push a tag beginning with `v`, such as `v0.2.1`, to build the firmware and create a GitHub release. Sign tags with `git tag -s v1.2.3` if you want the release provenance to rest on a key rather than on GitHub account control.

For normal use, download these files from the [latest GitHub release](https://github.com/nabobalis/Royal-Kludge-R75/releases/latest):

- `rk_r75_ansi_via.bin` - firmware to flash to the keyboard.
- `rk_r75_ansi_via.json` - VIA keyboard definition used by the VIA web app.
- `SHA256SUMS.txt` - SHA-256 checksums for both files.

The JSON file is not firmware and is not flashed to the keyboard. It tells VIA how to display and communicate with this R75 firmware.

## Flashing

The board uses the WB32 DFU bootloader. Flash only firmware built for the wired ANSI R75 (`342d:e484`) and keep a known-good recovery image available.

The firmware file produced by this repository is a `.bin` file, flashed at `0x08000000` with the commands below.

`firmware/Original Firmware.hex` is the stock Royal Kludge image inherited from the original repository. It is an Intel HEX file that carries its own load addresses, so it is flashed without `-s`:

```sh
wb32-dfu-updater_cli -t -D "Original Firmware.hex"
```

Use it only to return the keyboard to stock behaviour. It is an opaque vendor binary that this project cannot verify against any Royal Kludge source, and flashing it removes VIA support and every feature documented here.

### Windows

The recommended command-line method on Windows is [QMK MSYS](https://msys.qmk.fm/). QMK MSYS provides the QMK environment and includes the WB32 DFU flashing utility used by QMK.

1. Install the latest QMK MSYS and open the **QMK MSYS** terminal.
2. Download `rk_r75_ansi_via.bin` from the [latest release](https://github.com/nabobalis/Royal-Kludge-R75/releases/latest).
3. Put the keyboard into WB32 DFU bootloader mode:
   - If this firmware is already installed, hold `Fn` + `Right Alt`, then triple-tap `Q`.
   - Otherwise, use the hardware reset switch on the PCB.
   - Holding `Esc` while connecting the USB cable also reaches the bootloader, but QMK Bootmagic **erases EEPROM first**, so VIA remaps, macros and RGB settings are lost. Export a VIA backup before using it, and prefer the `Fn` + `Right Alt` sequence above. If the keyboard seems dead after holding `Esc` at plug-in, it is sitting in DFU mode; unplug and reconnect it.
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

   `0x08000000` is the WB32 firmware flash start address used by QMK. `-t` runs the updater non-interactively, clearing the MCU read protection without prompting, which is what QMK's own flash target does. Do not disconnect the keyboard while the firmware is being written.

7. Reset the keyboard back into application mode. The updater does not do this on its own after a write, so run it every time, exactly as QMK's flash target does:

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

### macOS

Install the WB32 updater with [Homebrew](https://formulae.brew.sh/formula/wb32-dfu-updater_cli):

```sh
brew install wb32-dfu-updater_cli
```

Download `rk_r75_ansi_via.bin`, enter bootloader mode with `Fn` + `Right Alt` then triple-tap `Q`, and verify the device is visible:

```sh
wb32-dfu-updater_cli -l
```

From the directory containing the firmware, flash it with:

```sh
wb32-dfu-updater_cli -t -s 0x08000000 -D rk_r75_ansi_via.bin
```

Then reset the keyboard back into application mode:

```sh
wb32-dfu-updater_cli -R
```

### Linux

Install `wb32-dfu-updater_cli` using one of the methods documented by the [upstream WB32 updater project](https://github.com/WestberryTech/wb32-dfu-updater). Fedora packages and a Homebrew package for other Linux systems are available; the utility can also be built from source.

Enter bootloader mode, verify the device, and flash the same `.bin` image used on Windows and macOS:

```sh
wb32-dfu-updater_cli -l
wb32-dfu-updater_cli -t -s 0x08000000 -D rk_r75_ansi_via.bin
```

If USB permissions prevent access, install the appropriate QMK/Linux `udev` rules rather than routinely running the flasher as root. See QMK's [Linux udev guidance](https://docs.qmk.fm/faq_build#linux-udev-rules).

Then reset the keyboard back into application mode:

```sh
wb32-dfu-updater_cli -R
```

### First flash / EEPROM reset

When moving to a firmware version that changes the layer structure or compiled keymap defaults, clear EEPROM once after flashing so VIA is initialized from the current defaults:

1. Allow the keyboard to boot normally after the new firmware has been flashed.
2. Hold `Fn` + `Right Alt`.
3. Triple-tap `Z`.

This intentionally clears saved VIA remaps and other EEPROM-backed settings and then resets the keyboard.

For later firmware updates, the protected bootloader sequence is `Fn` + `Right Alt`, then triple-tap `Q`.

## Verifying a release

The build is reproducible. Building the same commit against the pinned QMK revision with the same compiler reproduces the released `.bin` byte for byte, apart from the VIA EEPROM magic that QMK derives from the build date:

```sh
git clone https://github.com/qmk/qmk_firmware && cd qmk_firmware
git checkout <the ref pinned in .github/workflows/build.yml>
git submodule update --init --recursive
mkdir -p keyboards/rk/r75 && cp -a <this repo>/source/keyboards/rk/r75/ansi keyboards/rk/r75/ansi
qmk compile -j 0 -kb rk/r75/ansi -km via
sha256sum rk_r75_ansi_via.bin
```

Compare that against `SHA256SUMS.txt` from the release.

## Security notes

This firmware has no logging, storage or transmission of keystrokes, and no debug console, virtual serial port or dynamic macro feature is compiled in. The USB interfaces are the keyboard itself and the raw HID channel VIA needs.

That raw HID channel is worth understanding. As on any VIA-enabled keyboard, software running on the host with raw HID access can rewrite the keymap and encoder assignments, write the 16 VIA macro slots, and persist all of it to the keyboard's memory without any prompt. It can also assign a key to the bootloader or EEPROM-clear keycodes. VIA in the browser asks for per-device permission, but a native program does not. Grant HID access only to software you trust, and if you do not use VIA, set `VIA_ENABLE = no` in `keymaps/via/rules.mk` to remove the interface entirely.

## Licence

The repository is distributed under the GPL-3.0 text in [`LICENSE`](LICENSE). Files derived from QMK keep their `GPL-2.0-or-later` headers and `socd_cleaner.c` / `socd_cleaner.h` are Apache-2.0; both combine into a GPL-3.0 distribution.

## Using VIA

This firmware supports VIA, but the R75 definition is supplied by this repository rather than automatically downloaded by VIA. Use the release JSON as a draft keyboard definition.

1. Download `rk_r75_ansi_via.json` from the [latest release](https://github.com/nabobalis/Royal-Kludge-R75/releases/latest).
2. Open the [VIA web app](https://usevia.app/) in a Chromium-based browser with WebHID support, such as Chrome or Edge.
3. Open VIA's Settings and enable the **Design** tab if it is hidden.
4. Open **Design** and choose **Load Draft Definition**.
5. Select `rk_r75_ansi_via.json`.
6. Connect the keyboard and authorize it when the browser asks for access.
7. Open **Configure** / **Keymap**. Select the layer you want to edit, click a key on the keyboard diagram, and choose the replacement keycode.

VIA writes dynamic keymap changes to the keyboard's non-volatile memory, so normal remapping does not require rebuilding or reflashing the firmware.

Use VIA's **Save + Load** controls to export a backup before making large changes. That backup contains your VIA configuration; it is different from `rk_r75_ansi_via.json`, which describes the keyboard itself.

### Changing key assignments

For normal key remapping, do not edit the JSON definition. Load the JSON into VIA once, then make the changes in VIA's **Keymap** view.

The firmware exposes four layers. The protected Maintenance actions and Numpad toggle are documented in [`LAYERS.md`](LAYERS.md). Be careful when remapping the keys used to reach those functions, because it is possible to make them inconvenient to access.

### Changing the compiled default keymap

If you want different defaults to be built into the firmware rather than stored as a personal VIA configuration, edit:

`source/keyboards/rk/r75/ansi/keymaps/via/keymap.c`

Lighting defaults, including the colour, live in `source/keyboards/rk/r75/ansi/config.h`. Note that QMK applies the CIE 1931 lightness curve to the brightness value, so it is perceptual rather than a raw duty cycle.

Then build and flash a new firmware image.

VIA stores its dynamic keymap in EEPROM. Existing EEPROM settings take precedence over newly compiled defaults, so after intentionally changing the defaults in `keymap.c`, clear EEPROM once to seed VIA from the new defaults:

- hold `Fn` + `Right Alt`;
- triple-tap `Z`.

Clearing EEPROM deletes saved VIA remaps and other EEPROM-backed settings, so export a VIA backup first if you may want to restore them.

### Updating the VIA keyboard definition

Edit the repository source file:

`layouts/VIA Layout.json`

This file describes the keyboard to VIA. It is separate from the keymap stored in the keyboard. In particular:

- `vendorId` and `productId` must continue to match the firmware USB ID (`342d:e484`) unless the firmware is deliberately changed at the same time.
- `matrix.rows`, `matrix.cols`, and the matrix coordinates in `layouts.keymap` must match the firmware's physical switch matrix.
- `customKeycodes` must stay in the same order as the firmware's custom keycodes, which start at `QK_KB_0` in `keymaps/via/keymap.c`. Entry 0 is `SOCD Toggle`. VIA sends `QK_KB_0` for the first entry, so a keymap that starts its custom keycodes at `SAFE_RANGE` would leave the VIA button doing nothing.
- `menus` must match features actually implemented by the firmware; the current definition exposes RGB Matrix controls.
- the physical key arrangement is stored in `layouts.keymap` as KLE-style data.

For physical-layout edits, VIA recommends using [Keyboard Layout Editor](https://www.keyboard-layout-editor.com/). KLE cannot directly import the complete VIA definition. Copy only the contents of the VIA JSON's `layouts.keymap` array into KLE's **Raw data** view. When bringing changes back, export valid JSON from KLE and use that data to update `layouts.keymap`; do not paste KLE's relaxed/raw syntax directly into the VIA definition.

After editing the definition:

1. Open VIA's **Design** tab.
2. Load the edited file with **Load Draft Definition**.
3. Resolve any validation errors before using it normally.
4. Verify the physical key positions and matrix mapping.
5. Check all four layers, the encoder, RGB controls, and the `SOCD Toggle` custom keycode.
6. Remap a test key, disconnect/reconnect the keyboard, and confirm the mapping persists.
7. Export and re-import a VIA layout backup to confirm the definition still works with VIA's Save + Load flow.

If the JSON definition changes, update `layouts/VIA Layout.json` in the repository. The release workflow automatically publishes it as `rk_r75_ansi_via.json` in subsequent releases.

## Credits

Derived from the original Royal Kludge R75 QMK work by `snakkarike` and earlier contributors including `sdk66`, `irfanjmdn`, and `iamdanielv`. Existing source-file copyright and license notices are retained.
