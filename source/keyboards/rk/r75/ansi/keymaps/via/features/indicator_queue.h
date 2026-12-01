#pragma once

#include QMK_KEYBOARD_H

#define INDICATOR_RGB_DARK_RED 0x80, 0x00, 0x00

void indicator_enqueue(uint8_t led_index, uint32_t interval, uint8_t times_to_flash, uint8_t r, uint8_t g, uint8_t b);
void process_indicator_queue(uint8_t led_min, uint8_t led_max);
