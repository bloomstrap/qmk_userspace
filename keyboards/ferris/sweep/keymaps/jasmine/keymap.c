/* Copyright 2022 @ sajenim (https://github.com/althyria)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H
#include "beryl.h"

enum layers {
    BERYL,
    NAV,
    NUM,
    SYM,
    FUN,
};

enum custom_keycodes {
    SYM_MAG = SAFE_RANGE, // magic key of the symbol layer, see beryl.c
};

/* Dual Role Keys:
 * named TAP_HOLD, what the key types and then what it holds
 * https://precondition.github.io/home-row-mods */

#define R_ALT   LALT_T(KC_R)
#define T_SFT   LSFT_T(KC_T)
#define N_CTL   RCTL_T(KC_N)
#define I_SFT   RSFT_T(KC_I)
#define A_ALT   RALT_T(KC_A)
#define Q_GUI   LGUI_T(KC_Q)
#define X_GUI   RGUI_T(KC_X)

// Magic key, see beryl.c. Mod taps need a basic keycode, F24 is a stand-in and never sent.
#define MAG_CTL LCTL_T(KC_F24)

// Thumbs, OSS is one shot shift, see process_record_user.
#define BSP_NAV LT(NAV, KC_BSPC)
#define SPC_SYM LT(SYM, KC_SPC)
#define OSS_NUM LT(NUM, KC_LSFT)

// Automatic capitals on or off
#define AUTOCAP SENTENCE_CASE_TOGGLE

/* One Shot Keys:
 * https://github.com/qmk/qmk_firmware/blob/master/docs/one_shot_keys.md */

#define OS_LCTL OSM(MOD_LCTL)
#define OS_LSFT OSM(MOD_LSFT)
#define OS_LALT OSM(MOD_LALT)
#define OS_LGUI OSM(MOD_LGUI)
#define OS_RCTL OSM(MOD_RCTL)
#define OS_RSFT OSM(MOD_RSFT)
#define OS_RALT OSM(MOD_RALT)
#define OS_RGUI OSM(MOD_RGUI)

#include "g/keymap_combo.h" // layer names must be defined before engine include

// clang-format off

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [BERYL] = LAYOUT_split_3x5_2(
  //,--------------------------------------------.                    ,--------------------------------------------.
         KC_K,    KC_L,    KC_D,    KC_B,    KC_V,                         KC_J,  KC_DOT,    KC_U,    KC_O,    KC_Y,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
         KC_H,   R_ALT,   T_SFT, MAG_CTL,    KC_G,                         KC_M,   N_CTL,   I_SFT,   A_ALT,    KC_S,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
      KC_QUOT,   Q_GUI,    KC_P,    KC_C,    KC_W,                      KC_COMM,    KC_F, KC_QUES,   X_GUI,    KC_Z,
  //|--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------|
                                          BSP_NAV, SPC_SYM,       KC_E, OSS_NUM
                                      //`-----------------'  `-----------------'
  ),

  [NAV] = LAYOUT_split_3x5_2(
  //,--------------------------------------------.                   ,--------------------------------------------.
      XXXXXXX, KC_MPRV, KC_MPLY, KC_MNXT, KC_VOLU,                      KC_PGUP, KC_HOME,   KC_UP,  KC_END, XXXXXXX,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
      XXXXXXX, OS_LALT, OS_LSFT, OS_LCTL, KC_VOLD,                      KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT,  KC_DEL,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
      XXXXXXX, OS_LGUI, XXXXXXX, XXXXXXX, XXXXXXX,                      XXXXXXX, KC_BSPC, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------|
                                          _______, _______,    _______, _______
                                      //`-----------------'  `-----------------'
  ),

  [NUM] = LAYOUT_split_3x5_2(
  //,--------------------------------------------.                    ,--------------------------------------------.
      KC_LPRN,    KC_7,    KC_8,    KC_9, KC_RPRN,                      XXXXXXX, KC_PLUS, KC_MINS, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
         KC_0,    KC_4,    KC_5,    KC_6,  KC_EQL,                      XXXXXXX, OS_RCTL, OS_RSFT, OS_RALT, XXXXXXX,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
      KC_COMM,    KC_1,    KC_2,    KC_3,  KC_DOT,                      XXXXXXX, KC_SLSH, KC_ASTR, OS_RGUI, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------|
                                          _______, _______,    _______, _______
                                      //`-----------------'  `-----------------'
  ),

  [SYM] = LAYOUT_split_3x5_2(
  //,--------------------------------------------.                    ,--------------------------------------------.
      KC_SCLN, KC_RPRN, KC_LPRN, KC_COMM, KC_PERC,                       KC_LABK, KC_RABK,  KC_DLR, KC_QUOT,  KC_EQL,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
      KC_COLN, KC_MINS, KC_SLSH, SYM_MAG, KC_PLUS,                       KC_BSLS, KC_LCBR, KC_RCBR, KC_DQUO,  KC_DOT,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
      KC_EXLM, KC_HASH,  KC_GRV, KC_ASTR, KC_TILD,                       KC_UNDS, KC_LBRC, KC_RBRC, KC_PIPE, KC_AMPR,
  //|--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------|
                                          _______, _______,     KC_SPC, _______
                                      //`-----------------'  `-----------------'
  ),

  [FUN] = LAYOUT_split_3x5_2(
  //,--------------------------------------------.                    ,--------------------------------------------.
       KC_F12,   KC_F7,   KC_F8,   KC_F9, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, QK_BOOT,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
       KC_F11,   KC_F4,   KC_F5,   KC_F6, XXXXXXX,                      XXXXXXX, AUTOCAP, XXXXXXX, XXXXXXX, KC_SLEP,
  //|--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------|
       KC_F10,   KC_F1,   KC_F2,   KC_F3, XXXXXXX,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,  QK_RBT,
  //|--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------|
                                          _______, _______,    _______, _______
                                      //`-----------------'  `-----------------'
  ),
};

// clang-format on

/* Combos:
 * off while SYM is held, its symbols are typed as fast pairs on the same keys, e.g. "://" */

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode,
                          keyrecord_t *record) {
    return !layer_state_is(SYM);
}

// The combos used while typing can be rolled, their keys rarely meet in text.
uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        case word_delete:
        case key_tab:
        case key_enter:
            return COMBO_ROLL_TERM;
        default:
            return COMBO_TERM;
    }
}

/* Startup:
 * what the keyboard does when it powers on */

void keyboard_post_init_user(void) {
    // Ignore a default layer saved by older firmware, its number may now be another layer.
    default_layer_set((layer_state_t)1 << BERYL);

    // Automatic capitals start off, AUTOCAP turns them on.
    sentence_case_off();
}

/* Tri-state Layers:
 * setup FUN layer to activate when NAV & NUM is held */

layer_state_t layer_state_set_user(layer_state_t state) {
    // Activate function layer
    state = update_tri_layer_state(state, NAV, NUM, FUN);
    return state;
}

/* Chordal hold:
 * the thumb layers may be held with keys of either hand */

static bool is_thumb_layer(uint16_t keycode) {
    return keycode == BSP_NAV || keycode == SPC_SYM || keycode == OSS_NUM;
}

bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record,
                      uint16_t other_keycode, keyrecord_t *other_record) {
    return is_thumb_layer(tap_hold_keycode) ||
           get_chordal_hold_default(tap_hold_record, other_record);
}

/* Sentence case:
 * what each key means to the module, same as its default apart from the first case
 * https://getreuer.info/posts/keyboards/sentence-case */

char sentence_case_press_user(uint16_t keycode, keyrecord_t *record, uint8_t mods) {
    bool is_shifted  = (mods & MOD_MASK_SHIFT) != 0;
    bool is_shortcut = (mods & ~(MOD_MASK_SHIFT | MOD_BIT(KC_RALT))) != 0;

    switch (keycode) {
        // The module sees these before what they type, which it sees as well.
        case QK_MOD_TAP_GET_TAP_KEYCODE(MAG_CTL):
        case QK_LAYER_TAP_GET_TAP_KEYCODE(OSS_NUM):
        case SYM_MAG:
            return '\0';
    }

    if (!is_shortcut) {
        switch (keycode) {
            case KC_A ... KC_Z:
                return 'a';
            case KC_DOT:
                return is_shifted ? '#' : '.';
            case KC_1:
            case KC_SLSH:
                return is_shifted ? '.' : '#';
            case KC_EXLM:
            case KC_QUES:
                return '.';
            case KC_2 ... KC_0:
            case KC_AT ... KC_RPRN:
            case KC_MINS ... KC_SCLN:
            case KC_UNDS ... KC_COLN:
            case KC_GRV:
            case KC_COMM:
                return '#';
            case KC_SPC:
                return ' ';
            case KC_QUOT:
                return '\'';
        }
    }

    sentence_case_clear();
    return '\0';
}

/* Custom keycodes:
 * program the behaviour of any keycode */

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Tap-hold keys can only send basic keycodes, so one shot shift is handled here.
    if (keycode == OSS_NUM && record->tap.count > 0) {
        if (record->event.pressed) {
            add_oneshot_mods(MOD_BIT(KC_LSFT));
        }
        return false;
    }

    return process_beryl(keycode, record, MAG_CTL, SYM_MAG, SYM);
}
