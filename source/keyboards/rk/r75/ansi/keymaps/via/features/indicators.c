#include "caps_word.h"
#include "color.h"
#include "quantum.h"
#include "rgb_matrix.h"
#include "action_layer.h"

#include "indicators.h"
#include "defines.h"
#include "indicator_queue.h"
#include "socd_cleaner.h"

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

static void set_indicator_color(uint8_t led_min, uint8_t led_max, uint8_t index, uint8_t r, uint8_t g, uint8_t b) {
    if (index >= led_min && index < led_max) {
        RGB_MATRIX_INDICATOR_SET_COLOR(index, r, g, b);
    }
}

static void highlight_fn_keys(uint8_t led_min, uint8_t led_max) {
    // F1-F12, Delete, Home, Page Up and Page Down.
    for (uint8_t i = 5; i <= 20; i++) {
        set_indicator_color(led_min, led_max, i, 0xC0, 0x3D, 0x00);
    }
    // RGB controls: Esc, Backspace, arrows, [, ], backslash, ; and '.
    set_indicator_color(led_min, led_max, 2, 0, 255, 255);
    set_indicator_color(led_min, led_max, 3, 0, 255, 255);
    set_indicator_color(led_min, led_max, 4, 0, 255, 255);
    set_indicator_color(led_min, led_max, 21, 0, 255, 255);
    set_indicator_color(led_min, led_max, 35, 0, 255, 255);
    set_indicator_color(led_min, led_max, 36, 0, 255, 255);
    set_indicator_color(led_min, led_max, 37, 0, 255, 255);
    set_indicator_color(led_min, led_max, 38, 0, 255, 255);
    set_indicator_color(led_min, led_max, 60, 0, 255, 255);
    set_indicator_color(led_min, led_max, 61, 0, 255, 255);
    set_indicator_color(led_min, led_max, 63, 0, 255, 255);

    if (socd_cleaner_enabled) {
        set_indicator_color(led_min, led_max, 44, 0, 255, 0); // T: SOCD enabled
    } else {
        set_indicator_color(led_min, led_max, 44, 255, 0, 0); // T: SOCD disabled
    }
    set_indicator_color(led_min, led_max, 69, 0, 255, 0);      // N: toggle Numpad
    set_indicator_color(led_min, led_max, 0, 255, 0, 255);     // Right Alt: Maintenance
    set_indicator_color(led_min, led_max, 50, 255, 255, 255);  // Caps: toggle Caps Word
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    led_t host_leds = host_keyboard_led_state();

    if (layer_state_is(_MAINT)) {
        clear_led_range(led_min, led_max);
        set_indicator_color(led_min, led_max, 48, 0xFF, 0x00, 0x00); // Q: bootloader reset
        set_indicator_color(led_min, led_max, 74, 0x7A, 0x00, 0xFF); // Z: EEPROM clear
    } else if (layer_state_is(_FN)) {
        clear_led_range(led_min, led_max);
        highlight_fn_keys(led_min, led_max);
    } else if (layer_state_is(_NUMPAD)) {
        clear_led_range(led_min, led_max);
        // U I O, J K L, M , . plus / for the decimal point and Space for zero.
        static const uint8_t numpad_leds[] = {42, 41, 40, 57, 58, 59, 68, 67, 66, 65, 79};
        uint8_t r = host_leds.num_lock ? 0 : 0xFF;
        uint8_t g = host_leds.num_lock ? 0xFF : 0x60;
        for (uint8_t i = 0; i < sizeof(numpad_leds); i++) {
            set_indicator_color(led_min, led_max, numpad_leds[i], r, g, 0);
        }
    } else {
        bool effects_hidden = rgb_matrix_get_flags() == LED_FLAG_INDICATOR;
        if (effects_hidden) {
            clear_led_range(led_min, led_max);
        }
        if (host_leds.caps_lock) {
            // Caps Lock reads as a hole punched in the lit matrix. The dedicated
            // Caps LED on C4 signals it too, so nothing is lost by going dark.
            // With effects hidden the board is already dark and an unlit key
            // would say nothing, so fall back to amber there.
            if (effects_hidden) {
                set_indicator_color(led_min, led_max, 50, 0xFF, 0xA0, 0x00);
            } else {
                set_indicator_color(led_min, led_max, 50, 0, 0, 0);
            }
        } else if (is_caps_word_on()) {
            set_indicator_color(led_min, led_max, 50, 0xFF, 0xFF, 0xFF); // Caps Word
        }
    }

    process_indicator_queue(led_min, led_max);
    return true;
}
