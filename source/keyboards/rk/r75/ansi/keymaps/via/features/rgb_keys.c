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
                        rgb_matrix_set_flags_noeeprom(LED_FLAG_INDICATOR);
                        indicator_enqueue(79, 200, 3, INDICATOR_RGB_DARK_RED); // Space
                        indicator_enqueue(78, 200, 3, INDICATOR_RGB_DARK_RED); // Left Alt
                        indicator_enqueue(0, 200, 3, INDICATOR_RGB_DARK_RED);  // Right Alt
                    } break;
                    default: {
                        hsv_t current_hsv = rgb_matrix_get_hsv();
                        rgb_t rgb = hsv_to_rgb(current_hsv);
                        rgb_matrix_set_color_all(rgb.r, rgb.g, rgb.b);
                        rgb_matrix_set_flags_noeeprom(LED_FLAG_ALL);
                        blink_space(true);
                    } break;
                }
            }
            return false;
        case RM_NEXT:
            if (record->event.pressed) {
                rgb_matrix_step_noeeprom();
            }
            return false;
        case RM_PREV:
            if (record->event.pressed) {
                rgb_matrix_step_reverse_noeeprom();
            }
            return false;
        case RM_SPDU:
            if (record->event.pressed) {
                if (rgb_matrix_get_speed() >= (255 - RGB_MATRIX_SPD_STEP)) {
                    blink_arrows();
                    indicator_enqueue(61, 200, 4, INDICATOR_RGB_DARK_RED);
                    indicator_enqueue(60, 200, 2, RGB_BLACK);
                    blink_space(false);
                }
                rgb_matrix_increase_speed_noeeprom();
            }
            return false;
        case RM_SPDD:
            if (record->event.pressed) {
                if (rgb_matrix_get_speed() <= RGB_MATRIX_SPD_STEP) {
                    blink_arrows();
                    indicator_enqueue(61, 200, 2, RGB_BLACK);
                    indicator_enqueue(60, 200, 4, INDICATOR_RGB_DARK_RED);
                    blink_space(false);
                    rgb_matrix_set_speed_noeeprom(RGB_MATRIX_SPD_STEP);
                }
                rgb_matrix_decrease_speed_noeeprom();
            }
            return false;
        case RM_HUEU:
            if (record->event.pressed) {
                if (rgb_matrix_get_hue() >= (255 - RGB_MATRIX_HUE_STEP)) {
                    indicator_enqueue(40, 200, 4, INDICATOR_RGB_DARK_RED);
                    indicator_enqueue(41, 200, 2, RGB_BLACK);
                    blink_space(false);
                } else {
                    indicator_enqueue(40, 150, 1, RGB_WHITE);
                }
                rgb_matrix_increase_hue_noeeprom();
            }
            return false;
        case RM_HUED:
            if (record->event.pressed) {
                if (rgb_matrix_get_hue() <= RGB_MATRIX_HUE_STEP) {
                    indicator_enqueue(40, 200, 2, RGB_BLACK);
                    indicator_enqueue(41, 200, 4, INDICATOR_RGB_DARK_RED);
                    blink_space(false);
                } else {
                    indicator_enqueue(41, 150, 1, RGB_WHITE);
                }
                rgb_matrix_decrease_hue_noeeprom();
            }
            return false;
        case RM_SATU:
            if (record->event.pressed) {
                if (rgb_matrix_get_sat() >= (255 - RGB_MATRIX_SAT_STEP)) {
                    indicator_enqueue(59, 200, 4, INDICATOR_RGB_DARK_RED);
                    indicator_enqueue(58, 200, 2, RGB_BLACK);
                    blink_space(false);
                }
                rgb_matrix_increase_sat_noeeprom();
            } else {
                indicator_enqueue(59, 150, 1, RGB_WHITE);
            }
            return false;
        case RM_SATD:
            if (record->event.pressed) {
                if (rgb_matrix_get_sat() <= RGB_MATRIX_SAT_STEP) {
                    indicator_enqueue(59, 200, 2, RGB_BLACK);
                    indicator_enqueue(58, 200, 4, INDICATOR_RGB_DARK_RED);
                    blink_space(false);
                }
                rgb_matrix_decrease_sat_noeeprom();
            } else {
                indicator_enqueue(58, 150, 1, RGB_WHITE);
            }
            return false;
        case RM_VALU:
            if (record->event.pressed) {
                if (rgb_matrix_get_val() >= (RGB_MATRIX_MAXIMUM_BRIGHTNESS - RGB_MATRIX_VAL_STEP)) {
                    indicator_enqueue(66, 200, 4, INDICATOR_RGB_DARK_RED);
                    indicator_enqueue(67, 200, 2, RGB_BLACK);
                    blink_space(false);
                    blink_arrows();
                }
                rgb_matrix_increase_val_noeeprom();
            } else {
                indicator_enqueue(66, 150, 1, RGB_WHITE);
            }
            return false;
        case RM_VALD:
            if (record->event.pressed) {
                if (rgb_matrix_get_val() <= RGB_MATRIX_VAL_STEP) {
                    indicator_enqueue(66, 200, 2, RGB_BLACK);
                    indicator_enqueue(67, 200, 4, INDICATOR_RGB_DARK_RED);
                    blink_space(false);
                    blink_arrows();
                }
                rgb_matrix_decrease_val_noeeprom();
            } else {
                indicator_enqueue(67, 150, 1, RGB_WHITE);
            }
            return false;
    }
    return true;
}
