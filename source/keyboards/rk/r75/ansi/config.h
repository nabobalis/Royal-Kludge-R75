// Copyright 2024 DV (@iamdanielv)
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#define LED_WIN_LOCK_PIN B9
#define LED_MAC_PIN B8

/* SPI */
#define SPI_DRIVER SPIDQ
#define SPI_SCK_PIN B3
#define SPI_MOSI_PIN B5
#define SPI_MISO_PIN B4

/* Flash */
#define EXTERNAL_FLASH_SPI_SLAVE_SELECT_PIN C12
#define WEAR_LEVELING_LOGICAL_SIZE (WEAR_LEVELING_BACKING_SIZE / 2)

/* WS2812
 *
 * SPI rather than bitbang. Bitbang masks every interrupt for 2.2-3.0 ms per
 * frame, and because this MCU runs ChibiOS periodic ticks with no catch-up,
 * that destroys around 230 SysTick ticks per frame and makes QMK's millisecond
 * clock run 12-13% slow whenever RGB is on. PB15 is SPIM2_MO at AF5, which is
 * already QMK's default, so no WS2812_SPI_MOSI_PAL_MODE override belongs here.
 * 96 MHz / 32 = 3.000 MHz exactly.
 */
#define WS2812_SPI_DRIVER SPIDM2
#define WS2812_SPI_DIVISOR 32

/* RGB Matrix */
#define RGB_MATRIX_FRAMEBUFFER_EFFECTS
#define RGB_MATRIX_KEYPRESSES
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_SOLID_COLOR

// British racing green. Hue 109 of 255 is about 154 degrees; with the default
// saturation of 255 and the value below, QMK's conversion lands on #004225
// exactly. Saturation is deliberately not defined: 255 is already the default
// and qmk lint --strict rejects redefining a value that is already the default.
// Saturated means one channel carries most of the load, so the array pulls a
// fraction of what the old white default did.
#define RGB_MATRIX_DEFAULT_HUE 109
// Boot brightness, not a ceiling; brightness-up still reaches 255.
//
// Current tracks the number of channels lit, not the colour. A fully saturated
// primary drives one channel, so even at 255 the array pulls about 200 mA and
// the board stays near 300 mA against the 500 mA declared in its USB
// descriptor. White drives all three and is the only case that overruns it:
// roughly 700 mA at 255, fine on a desktop port but able to trip a bus-powered
// hub or front-panel header, where the symptom is flicker or a reconnect loop.
// QMK applies the CIE 1931 curve here, so 147 is a 26% duty, not 58%.
#define RGB_MATRIX_DEFAULT_VAL 147
