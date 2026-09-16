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

/* RGB Matrix */
#define RGB_MATRIX_FRAMEBUFFER_EFFECTS
#define RGB_MATRIX_KEYPRESSES
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_SOLID_COLOR
#define RGB_MATRIX_DEFAULT_SAT 0
// Boot brightness, not a ceiling. QMK applies the CIE 1931 curve to this value,
// so 211 is a 62% PWM duty: all 80 LEDs at white then draw roughly 470 mA, just
// inside the 500 mA this firmware declares in its USB descriptor. Brightness-up
// still reaches 255, which is full drive and about 700 mA. That is fine on a
// desktop port but can trip a bus-powered hub, KVM or front-panel header, where
// the symptom is flicker or a reconnect loop rather than a clean failure.
#define RGB_MATRIX_DEFAULT_VAL 211
