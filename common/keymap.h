/**
 * SPDX-FileCopyrightText: 2024 Christoph Cullmann <christoph@cullmann.io>
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

// our layers
enum my_layers {
    _DEF,
    _NUM,
    _NAV,
    _SYM,
    _FUN
};

// keys with tap hold functions
enum my_tap_hold {
    CC_C = RALT_T(KC_C),
    CC_R = LALT_T(KC_R),
    CC_S = LCTL_T(KC_S),
    CC_T = LSFT_T(KC_T),
    CC_M = LGUI_T(KC_M),

    CC_P = RGUI_T(KC_P),
    CC_N = RSFT_T(KC_N),
    CC_A = RCTL_T(KC_A),
    CC_I = LALT_T(KC_I),
    CC_U = RALT_T(KC_U),

    CC_SYM = LT(_SYM, KC_E),
    CC_NUM = LT(_NUM, KC_SPC),
    CC_NAV = LT(_NAV, KC_SPC),
    CC_FUN = LT(_FUN, KC_SPC)
};

// our keymap
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[_DEF] = LAYOUT(
    KC_V,    KC_L,    KC_Y,    KC_W,    KC_J,    KC_Q,    KC_F,    KC_O,    KC_DOT,  KC_SCLN,
    CC_C,    CC_R,    CC_S,    CC_T,    CC_M,    CC_P,    CC_N,    CC_A,    CC_I,    CC_U,
    KC_Z,    KC_X,    KC_G,    KC_D,    KC_K,    KC_B,    KC_H,    KC_QUOT, KC_COMM, KC_SLSH,
                               CC_SYM,  CC_NUM,  CC_NAV,  CC_FUN
),

[_NUM] = LAYOUT(
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, QK_RBT,  KC_LBRC, KC_7,    KC_8,    KC_9,    KC_RBRC,
    KC_RALT, KC_LALT, KC_LCTL, KC_LSFT, KC_LGUI, KC_EQL,  KC_4,    KC_5,    KC_6,    KC_SLSH,
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_BSLS, KC_1,    KC_2,    KC_3,    KC_GRV,
                               XXXXXXX, XXXXXXX, KC_MINS, KC_0
),

[_NAV] = LAYOUT(
    XXXXXXX, KC_PGUP, KC_UP,   KC_PGDN, XXXXXXX, QK_RBT,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    KC_HOME, KC_LEFT, KC_DOWN, KC_RGHT, KC_END,  KC_RGUI, KC_RSFT, KC_RCTL, KC_LALT, KC_RALT,
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                               KC_TAB,  KC_ENT,  XXXXXXX, XXXXXXX
),

[_SYM] = LAYOUT(
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, QK_BOOT, KC_LCBR, KC_AMPR, KC_ASTR, KC_LPRN, KC_RCBR,
    KC_RALT, KC_LALT, KC_LCTL, KC_LSFT, KC_LGUI, KC_PLUS, KC_DLR,  KC_PERC, KC_CIRC, KC_QUES,
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PIPE, KC_EXLM, KC_AT,   KC_HASH, KC_TILD,
                               XXXXXXX, XXXXXXX, KC_UNDS, KC_RPRN
),

[_FUN] = LAYOUT(
    KC_F12,  KC_F7,   KC_F8,   KC_F9,   KC_PSCR, QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
    KC_F11,  KC_F4,   KC_F5,   KC_F6,   KC_DEL,  KC_RGUI, KC_RSFT, KC_RCTL, KC_LALT, KC_RALT,
    KC_F10,  KC_F1,   KC_F2,   KC_F3,   KC_INS,  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                               KC_BSPC, KC_ESC,  XXXXXXX, XXXXXXX
)

};

#ifdef FLOW_TAP_TERM
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t* record,
                           uint16_t prev_keycode) {
  // Only apply Flow Tap when following a letter key, and not hotkeys.
  if (get_tap_keycode(prev_keycode) <= KC_Z &&
      (get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) == 0) {
    switch (keycode) {
        // home row
        case CC_C:
        case CC_R:
        case CC_S:
        case CC_T:
        case CC_M:
        case CC_P:
        case CC_N:
        case CC_A:
        case CC_I:
        case CC_U:
            return FLOW_TAP_TERM;

        default:
            return 0;
    }
  }

  return 0;  // Disable Flow Tap otherwise.
}
#endif  // FLOW_TAP_TERM

void keyboard_post_init_user(void) {
#ifdef RGBLIGHT_ENABLE
    // underglow
    rgblight_mode_noeeprom(RGBLIGHT_DEFAULT_MODE);
#endif

#ifdef RGB_MATRIX_ENABLE
    // per-key
    rgb_matrix_mode_noeeprom(RGB_MATRIX_DEFAULT_MODE);
#endif
}

// alternate repeat key
// see https://docs.qmk.fm/features/repeat_key#defining-alternate-keys
uint16_t get_alt_repeat_key_keycode_user(uint16_t keycode, uint8_t mods) {
    const bool shifted = (mods & MOD_MASK_SHIFT);  // Was Shift held?
    switch (keycode) {
        // convert: TAB => SHIFT-TAB and vice versa (indent vs. unindent)
        case KC_TAB:
            return shifted ? KC_TAB : S(KC_TAB);

        // convert: < => > and vive versa
        case KC_COMM:
            if (shifted)
              return S(KC_DOT);
            break;

        case KC_DOT:
            if (shifted)
              return S(KC_COMM);
            break;

        default:
            break;
    }

    // use default alternate result
    return KC_TRNS;
}

// make repeat key work with layer switching
// https://getreuer.info/posts/keyboards/faqs/index.html#layer-tap-repeat-key
bool remember_last_key_user(uint16_t keycode, keyrecord_t* record,
                            uint8_t* remembered_mods) {
  if (keycode == CC_SYM) { return false; }
  if (keycode == CC_FUN) { return false; }
  return true;
}

// make repeat key work with layer switching
// https://getreuer.info/posts/keyboards/faqs/index.html#layer-tap-repeat-key
bool process_record_user(uint16_t keycode, keyrecord_t* record) {
  switch (keycode) {
    // SYM layer on hold, Repeat Key on tap.
    case CC_SYM:
      if (record->tap.count) {
        repeat_key_invoke(&record->event);
        return false;
      }
      break;

    // FUN layer on hold, Alternate Repeat Key on tap
    case CC_FUN:
      if (record->tap.count) {
        alt_repeat_key_invoke(&record->event);
        return false;
      }
      break;

    default:
      break;
  }

  // keep defaults on
  return true;
}
