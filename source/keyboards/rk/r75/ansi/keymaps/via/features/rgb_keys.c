#include "quantum.h"
#include "rgb_matrix.h"

#include "indicators.h"
#include "rgb_keys.h"
#include "indicator_queue.h"

bool process_rgb_keys(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case RM_TOGG:
            if (record->event.pressed) {
                switch (rgb_matrix_get_flags()) {
                    case LED_FLAG_ALL: {
                        rgb_matrix_set_flags(LED_FLAG_INDICATOR);
                        indicator_enqueue(79, 200, 3, INDICATOR_RGB_DARK_RED); // Space
                        indicator_enqueue(78, 200, 3, INDICATOR_RGB_DARK_RED); // Left Alt
                        indicator_enqueue(0, 200, 3, INDICATOR_RGB_DARK_RED);  // Right Alt
                    } break;
                    default: {
                        hsv_t current_hsv = rgb_matrix_get_hsv();
                        rgb_t rgb = hsv_to_rgb(current_hsv);
                        rgb_matrix_set_color_all(rgb.r, rgb.g, rgb.b);
                        rgb_matrix_set_flags(LED_FLAG_ALL);
                        blink_space(true);
                    } break;
                }
            }
            return false;
        case RM_NEXT:
            if (record->event.pressed) {
                rgb_matrix_step();
            }
            return false;
        case RM_PREV:
            if (record->event.pressed) {
                rgb_matrix_step_reverse();
            }
            return false;
        case RM_SPDU:
            if (record->event.pressed) {
                if (rgb_matrix_get_speed() >= (255 - RGB_MATRIX_SPD_STEP)) {
                    indicator_enqueue(4, 200, 4, INDICATOR_RGB_DARK_RED); // Right
                    indicator_enqueue(2, 200, 2, RGB_BLACK);              // Left
                    blink_space(false);
                }
                rgb_matrix_increase_speed();
            }
            return false;
        case RM_SPDD:
            if (record->event.pressed) {
                if (rgb_matrix_get_speed() <= RGB_MATRIX_SPD_STEP) {
                    indicator_enqueue(4, 200, 2, RGB_BLACK);              // Right
                    indicator_enqueue(2, 200, 4, INDICATOR_RGB_DARK_RED); // Left
                    blink_space(false);
                    rgb_matrix_set_speed(0);
                } else {
                    rgb_matrix_decrease_speed();
                }
            }
            return false;
        case RM_HUEU:
            // Hue is circular, so there is no limit to signal.
            if (record->event.pressed) {
                indicator_enqueue(37, 150, 1, RGB_WHITE); // ]
                rgb_matrix_increase_hue();
            }
            return false;
        case RM_HUED:
            if (record->event.pressed) {
                indicator_enqueue(38, 150, 1, RGB_WHITE); // [
                rgb_matrix_decrease_hue();
            }
            return false;
        case RM_SATU:
            if (record->event.pressed) {
                if (rgb_matrix_get_sat() >= (255 - RGB_MATRIX_SAT_STEP)) {
                    indicator_enqueue(61, 200, 4, INDICATOR_RGB_DARK_RED); // '
                    indicator_enqueue(60, 200, 2, RGB_BLACK);              // ;
                    blink_space(false);
                } else {
                    indicator_enqueue(61, 150, 1, RGB_WHITE);
                }
                rgb_matrix_increase_sat();
            }
            return false;
        case RM_SATD:
            if (record->event.pressed) {
                if (rgb_matrix_get_sat() <= RGB_MATRIX_SAT_STEP) {
                    indicator_enqueue(61, 200, 2, RGB_BLACK);              // '
                    indicator_enqueue(60, 200, 4, INDICATOR_RGB_DARK_RED); // ;
                    blink_space(false);
                } else {
                    indicator_enqueue(60, 150, 1, RGB_WHITE);
                }
                rgb_matrix_decrease_sat();
            }
            return false;
        case RM_VALU:
            if (record->event.pressed) {
                if (rgb_matrix_get_val() >= (RGB_MATRIX_MAXIMUM_BRIGHTNESS - RGB_MATRIX_VAL_STEP)) {
                    indicator_enqueue(63, 200, 4, INDICATOR_RGB_DARK_RED); // Up
                    indicator_enqueue(3, 200, 2, RGB_BLACK);               // Down
                    blink_space(false);
                } else {
                    indicator_enqueue(63, 150, 1, RGB_WHITE);
                }
                rgb_matrix_increase_val();
            }
            return false;
        case RM_VALD:
            if (record->event.pressed) {
                if (rgb_matrix_get_val() <= RGB_MATRIX_VAL_STEP) {
                    indicator_enqueue(63, 200, 2, RGB_BLACK);              // Up
                    indicator_enqueue(3, 200, 4, INDICATOR_RGB_DARK_RED);  // Down
                    blink_space(false);
                } else {
                    indicator_enqueue(3, 150, 1, RGB_WHITE);
                }
                rgb_matrix_decrease_val();
            }
            return false;
    }
    return true;
}
