#include "color.h"
#include "quantum.h"
#include "rgb_matrix.h"
#include "action_layer.h"

#include "indicators.h"
#include "defines.h"
#include "indicator_queue.h"

void blink_arrows(void) {
    indicator_enqueue(2, 200, 3, RGB_WHITE);  // Left
    indicator_enqueue(3, 200, 3, RGB_WHITE);  // Down
    indicator_enqueue(63, 200, 3, RGB_WHITE); // Up
    indicator_enqueue(4, 200, 3, RGB_WHITE);  // Right
}

void blink_space(bool extended) {
    indicator_enqueue(79, 200, 3, RGB_WHITE);
    if (extended) {
        indicator_enqueue(78, 200, 3, RGB_BLACK); // Left Alt
        indicator_enqueue(0, 200, 3, RGB_BLACK);  // Right Alt
    }
}

static void clear_led_range(uint8_t led_min, uint8_t led_max) {
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_INDICATOR_SET_COLOR(i, 0, 0, 0);
    }
}

static void fill_led_range(uint8_t led_min, uint8_t led_max, uint8_t r, uint8_t g, uint8_t b) {
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_INDICATOR_SET_COLOR(i, r, g, b);
    }
}

static void highlight_fn_keys(uint8_t led_min, uint8_t led_max) {
    hsv_t current_hsv = rgb_matrix_get_hsv();
    current_hsv.v = 255;

    rgb_t current_rgb = hsv_to_rgb(current_hsv);
    rgb_t highlight = get_complementary_color(current_rgb, false);

    // Number row 1 through = (LEDs 23 through 34).
    for (uint8_t i = 23; i <= 34; i++) {
        RGB_MATRIX_INDICATOR_SET_COLOR(i, highlight.r, highlight.g, highlight.b);
    }
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t current_layer = get_highest_layer(layer_state);

    if (current_layer == _BASE && rgb_matrix_get_flags() == LED_FLAG_INDICATOR) {
        clear_led_range(led_min, led_max);
    }

    switch (current_layer) {
        case _FN:
            fill_led_range(led_min, led_max, 0xC0, 0x3D, 0x00);
            highlight_fn_keys(led_min, led_max);
            // Right Shift opens the configuration layer while Fn is held.
            RGB_MATRIX_INDICATOR_SET_COLOR(64, 0, 255, 255);
            // Right Alt opens the maintenance layer while Fn is held.
            RGB_MATRIX_INDICATOR_SET_COLOR(0, 255, 0, 255);
            break;

        case _MAINT:
            clear_led_range(led_min, led_max);
            // Q: triple tap bootloader reset. Z: triple tap EEPROM clear.
            RGB_MATRIX_INDICATOR_SET_COLOR(48, 0xFF, 0x00, 0x00);
            RGB_MATRIX_INDICATOR_SET_COLOR(74, 0x7A, 0x00, 0xFF);
            break;

        case _NUMPAD:
            clear_led_range(led_min, led_max);
            // The number row becomes keypad 1-0, minus and plus.
            for (uint8_t i = 23; i <= 34; i++) {
                RGB_MATRIX_INDICATOR_SET_COLOR(i, 0, 255, 0);
            }
            break;

        case _CONFIG:
            fill_led_range(led_min, led_max, 0x00, 0x00, 0x80);
            RGB_MATRIX_INDICATOR_SET_COLOR(44, 0xFF, 0x00, 0x00); // T: toggle SOCD
            RGB_MATRIX_INDICATOR_SET_COLOR(69, 0x00, 0xFF, 0x00); // N: toggle numpad layer
            break;

        default:
            break;
    }

    process_indicator_queue(led_min, led_max);
    return true;
}
