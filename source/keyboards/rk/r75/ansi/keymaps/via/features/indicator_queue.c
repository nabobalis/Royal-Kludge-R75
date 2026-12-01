#include "indicator_queue.h"
#include "rgb_matrix.h"

#define INDICATOR_QUEUE_MAX 20

typedef struct {
    bool     active;
    uint8_t  led_index;
    uint32_t last_update;
    uint32_t interval;
    uint8_t  times_to_flash;
    uint8_t  r;
    uint8_t  g;
    uint8_t  b;
} indicator_t;

static indicator_t indicator_queue[INDICATOR_QUEUE_MAX];

void indicator_enqueue(uint8_t led_index, uint32_t interval, uint8_t times_to_flash, uint8_t r, uint8_t g, uint8_t b) {
    if (times_to_flash == 0) {
        return;
    }

    // Reuse an active slot for the same LED so rapid repeats restart the blink
    // rather than racing multiple timers or exhausting the queue.
    indicator_t *slot = NULL;
    for (int i = 0; i < INDICATOR_QUEUE_MAX; i++) {
        if (indicator_queue[i].active && indicator_queue[i].led_index == led_index) {
            slot = &indicator_queue[i];
            break;
        }
        if (slot == NULL && !indicator_queue[i].active) {
            slot = &indicator_queue[i];
        }
    }

    if (slot == NULL) {
        return;
    }

    slot->active         = true;
    slot->led_index      = led_index;
    slot->last_update    = timer_read32();
    slot->interval       = interval;
    slot->times_to_flash = times_to_flash > 127 ? 254 : (uint8_t)(times_to_flash * 2);
    slot->r              = r;
    slot->g              = g;
    slot->b              = b;
}

void process_indicator_queue(uint8_t led_min, uint8_t led_max) {
    for (int i = 0; i < INDICATOR_QUEUE_MAX; i++) {
        indicator_t *ind = &indicator_queue[i];
        if (!ind->active) {
            continue;
        }

        if (timer_elapsed32(ind->last_update) >= ind->interval) {
            ind->last_update = timer_read32();
            if (ind->times_to_flash > 0) {
                ind->times_to_flash--;
            }
            if (ind->times_to_flash == 0) {
                ind->active      = false;
                ind->last_update = 0;
                continue;
            }
        }

        // times_to_flash counts down from an even number, so the even phase
        // is the first one and must show the requested colour.
        if (ind->times_to_flash % 2 == 0) {
            RGB_MATRIX_INDICATOR_SET_COLOR(ind->led_index, ind->r, ind->g, ind->b);
        } else {
            RGB_MATRIX_INDICATOR_SET_COLOR(ind->led_index, 0xFF - ind->r, 0xFF - ind->g, 0xFF - ind->b);
        }
    }
}
