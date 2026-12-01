// Copyright 2024 SDK (@sdk66)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

#include "features/defines.h"
#include "features/maintenance.h"
#include "features/rgb_keys.h"
#include "features/socd_cleaner.h"

// SOCD cleaning is enabled by default. W/S and A/D both use last-input priority.
socd_cleaner_t socd_v = {{KC_W, KC_S}, SOCD_CLEANER_LAST};
socd_cleaner_t socd_h = {{KC_A, KC_D}, SOCD_CLEANER_LAST};

enum tap_dance_keys {
    TD_RESET,
    TD_CLEAR,
};

// QK_KB_0 is what VIA sends for customKeycodes[0]; SAFE_RANGE (QK_USER) is not.
// Keep this aligned with "customKeycodes" in layouts/VIA Layout.json.
enum custom_keycodes {
    SOCD_TOG = QK_KB_0,
};

tap_dance_action_t tap_dance_actions[] = {
    [TD_RESET] = ACTION_TAP_DANCE_FN(safe_reset),
    [TD_CLEAR] = ACTION_TAP_DANCE_FN(safe_clear),
};

// SOCD cleaning is remembered across power cycles. The magic byte distinguishes
// "written by this firmware" from a zeroed or foreign EEPROM word, which would
// otherwise read back as "disabled" and silently flip the default.
#define USER_CONFIG_MAGIC 0x52

typedef union {
    uint32_t raw;
    struct {
        uint8_t magic : 8;
        bool    socd_enabled : 1;
    };
} user_config_t;

static user_config_t user_config;

// Called by QMK whenever EEPROM is cleared, including the Fn + Right Alt, Z path.
void eeconfig_init_user(void) {
    user_config.raw          = 0;
    user_config.magic        = USER_CONFIG_MAGIC;
    user_config.socd_enabled = true;
    eeconfig_update_user(user_config.raw);
}

// NKRO is a fixed firmware policy for this keymap. Persist it once if older
// firmware left an NKRO-off value in EEPROM; subsequent boots require no write.
void keyboard_post_init_user(void) {
    if (!keymap_config.nkro) {
        keymap_config.nkro = true;
        eeconfig_update_keymap(&keymap_config);
    }

    user_config.raw = eeconfig_read_user();
    if (user_config.magic != USER_CONFIG_MAGIC) {
        eeconfig_init_user();
    }
    socd_cleaner_enabled = user_config.socd_enabled;
}

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_ESC,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,    KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,   KC_F12,   KC_DEL,   KC_MUTE,
        KC_GRV,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC,  KC_HOME,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,     KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS,  KC_PGUP,
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,     KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,            KC_ENT,   KC_PGDN,
        KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,     KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_RSFT,            KC_UP,
        KC_LCTL,  KC_LCMD,  KC_LALT,                      KC_SPC,                                 KC_RALT,  MO(_FN),              KC_LEFT,  KC_DOWN,  KC_RGHT
    ),

    [_FN] = LAYOUT(
        RM_TOGG,  KC_MYCM,  KC_WHOM,  KC_MAIL,  KC_CALC,  KC_MSEL,  KC_MSTP,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_SCRL,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  RM_PREV,  KC_PSCR,
        _______,  _______,  _______,  _______,  _______,  SOCD_TOG, _______,  _______,  _______,  _______,  _______,  RM_HUED,  RM_HUEU,  RM_NEXT,  KC_PAUSE,
        CW_TOGG,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  RM_SATD,  RM_SATU,            _______,  KC_END,
        _______,  _______,  _______,  _______,  _______,  _______,  TG(_NUMPAD), _______, _______, _______,  _______,  _______,            RM_VALU,
        _______,  _______,  _______,                      _______,                                 MO(_MAINT), _______,           RM_SPDD,  RM_VALD,  RM_SPDU
    ),

    [_MAINT] = LAYOUT(
        _______,  _______,        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  TD(TD_RESET),   _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,  _______,
        _______,  TD(TD_CLEAR),   _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,            _______,
        _______,  _______,        _______,                      _______,                                 _______,  _______,            _______,  _______,  _______
    ),

    // Embedded keypad under the right hand: U I O / J K L / M , . are 7-9, 4-6,
    // 1-3, Space is zero and / is the decimal point. N stays transparent so
    // Fn + N can still toggle the layer off from the Fn layer underneath.
    [_NUMPAD] = LAYOUT(
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  KC_P7,    KC_P8,    KC_P9,    _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  KC_P4,    KC_P5,    KC_P6,    _______,  _______,            _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,  _______,  KC_P1,    KC_P2,    KC_P3,    KC_PDOT,  _______,            _______,
        _______,  _______,  _______,                      KC_P0,                                   _______,  _______,            _______,  _______,  _______
    ),
};

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]   = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [_FN]     = {ENCODER_CCW_CW(KC_MRWD, KC_MFFD)},
    [_MAINT]  = {ENCODER_CCW_CW(_______, _______)},
    [_NUMPAD] = {ENCODER_CCW_CW(_______, _______)},
};
#endif
// clang-format on

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Do not allow VIA or any remapped QMK Magic keycode to turn NKRO off.
    switch (keycode) {
        case QK_MAGIC_NKRO_OFF:
        case QK_MAGIC_TOGGLE_NKRO:
            return false;
        case QK_MAGIC_NKRO_ON:
            if (!keymap_config.nkro) {
                keymap_config.nkro = true;
                eeconfig_update_keymap(&keymap_config);
            }
            return false;
        default:
            break;
    }

    if (!process_socd_cleaner(keycode, record, &socd_v)) {
        return false;
    }
    if (!process_socd_cleaner(keycode, record, &socd_h)) {
        return false;
    }
    if (!process_rgb_keys(keycode, record)) {
        return false;
    }

    // Keypad keycodes arrive at the host as navigation keys when Num Lock is
    // off, so switch it on as the Numpad layer turns on.
    if (keycode == TG(_NUMPAD) && record->event.pressed) {
        if (!layer_state_is(_NUMPAD) && !host_keyboard_led_state().num_lock) {
            tap_code(KC_NUM);
        }
        return true;
    }

    if (keycode == SOCD_TOG && record->event.pressed) {
        socd_cleaner_enabled = !socd_cleaner_enabled;
        // Reset the report along with held state so an untracked key cannot
        // remain pressed when cleaning resumes. Leave unrelated keys alone.
        del_key(socd_v.keys[0]);
        del_key(socd_v.keys[1]);
        del_key(socd_h.keys[0]);
        del_key(socd_h.keys[1]);
        socd_v.held[0] = socd_v.held[1] = false;
        socd_h.held[0] = socd_h.held[1] = false;
        send_keyboard_report();
        user_config.magic        = USER_CONFIG_MAGIC;
        user_config.socd_enabled = socd_cleaner_enabled;
        eeconfig_update_user(user_config.raw);
        return false;
    }

    return true;
}
