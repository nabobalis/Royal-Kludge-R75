#include "indicator_queue.h"

indicator_t indicator_queue[INDICATOR_QUEUE_MAX];

rgb_led_t get_complementary_color(rgb_led_t rgb_led) {
    return (rgb_led_t){
        .r = 0xFF - rgb_led.r,
        .g = 0xFF - rgb_led.g,
        .b = 0xFF - rgb_led.b,
    };
}

void indicator_enqueue(uint8_t led_index, uint32_t interval, uint8_t times_to_flash, uint8_t r, uint8_t g, uint8_t b) {
    for (int i = 0; i < INDICATOR_QUEUE_MAX; i++) {
        if (!indicator_queue[i].active) {
            indicator_queue[i].active         = true;
            indicator_queue[i].led_index      = led_index;
            indicator_queue[i].last_update    = timer_read32();
            indicator_queue[i].interval       = interval;
            indicator_queue[i].times_to_flash = times_to_flash * 2;
            indicator_queue[i].r              = r;
            indicator_queue[i].g              = g;
            indicator_queue[i].b              = b;
            break;
        }
    }
}

void process_indicator_queue(uint8_t led_min, uint8_t led_max) {
    for (int i = 0; i < INDICATOR_QUEUE_MAX; i++) {
        if (indicator_queue[i].active) {
            if (timer_elapsed32(indicator_queue[i].last_update) >= indicator_queue[i].interval) {
                indicator_queue[i].last_update = timer_read32();

                if (indicator_queue[i].times_to_flash) {
                    indicator_queue[i].times_to_flash--;
                }

                if (indicator_queue[i].times_to_flash == 0) {
                    indicator_queue[i].active      = false;
                    indicator_queue[i].last_update = 0;
                    continue;
                }
            }

            // times_to_flash counts down from an even number, so the even phase
            // is the first one and must show the requested colour.
            if (indicator_queue[i].times_to_flash % 2 == 0) {
                INDICATOR_Q_MATRIX_SET_COLOR(indicator_queue[i]);
            } else {
                rgb_led_t this_rgb_led = INDICATOR_Q_GET_RGB_LED(indicator_queue[i]);
                rgb_led_t alt          = get_complementary_color(this_rgb_led);
                INDICATOR_Q_MATRIX_SET_COLOR_CUSTOM(indicator_queue[i], alt.r, alt.g, alt.b);
            }
        }
    }
}
