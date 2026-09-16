#include "maintenance.h"
#include "quantum.h"

void safe_reset(tap_dance_state_t *state, void *user_data) {
    if (state->count >= 3) {
        reset_keyboard();
    }
}

void safe_clear(tap_dance_state_t *state, void *user_data) {
    if (state->count >= 3) {
        eeconfig_init();
        soft_reset_keyboard();
    }
}
