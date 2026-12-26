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

#include "beryl.h"

sequence_t magic_key(uint16_t previous) {
    // clang-format off
    switch (previous) {
        case KC_I: return (sequence_t){{KC_P}};
        case KC_M: return (sequence_t){{KC_DOT}};
        case KC_N: return (sequence_t){{KC_F}};
        case KC_R: return (sequence_t){{KC_L}};
        case KC_U: return (sequence_t){{KC_I}};
        case KC_Y: return (sequence_t){{KC_S}};
        case KC_QUOT: return (sequence_t){{KC_V}};

        // On the same finger as the magic key, a double tap is easier
        case KC_B:
        case KC_C:
        case KC_G:
        case KC_V:
        case KC_W: return (sequence_t){{KC_NO}};
    }
    // clang-format on

    // Every other letter repeats
    bool is_letter = previous >= KC_A && previous <= KC_Z;
    return (sequence_t){{is_letter ? previous : KC_NO}};
}

static uint16_t swap(uint16_t pressed, uint16_t a, uint16_t b) {
    if (pressed == a) return b;
    if (pressed == b) return a;
    return pressed;
}

uint16_t adaptive_key(uint16_t previous, uint16_t pressed) {
    // clang-format off
    switch (previous) {
        case KC_A: return swap(pressed, KC_E, KC_Y);
        case KC_H: return swap(pressed, KC_A, KC_R);
        case KC_N: return swap(swap(pressed, KC_H, KC_DOT), KC_R, KC_COMM);
        case KC_U: return swap(pressed, KC_F, KC_T);
    }
    return pressed;
    // clang-format on
}

uint16_t adaptive_symbol(uint16_t previous, uint16_t pressed) {
    // clang-format off
    switch (previous) {
        case KC_ASTR: return swap(pressed, KC_COMM, KC_LCBR);
        case KC_DQUO: return swap(pressed, KC_QUOT, KC_AMPR);
        case KC_EXLM: return swap(pressed, KC_LPRN, KC_LCBR);
        case KC_LPRN: return swap(pressed, KC_EXLM, KC_RCBR);
        case KC_QUOT: return swap(pressed, KC_DQUO, KC_TILD);
    }
    return pressed;
    // clang-format on
}

static bool is_letter_or_digit(uint16_t keycode) {
    return keycode >= KC_A && keycode <= KC_0;
}

static bool is_symbol(uint16_t keycode) {
    bool    is_shifted = IS_QK_MODS(keycode);
    uint8_t key        = is_shifted ? QK_MODS_GET_BASIC_KEYCODE(keycode) : keycode;

    return (key >= KC_MINS && key <= KC_SLSH) || (is_shifted && key >= KC_1 && key <= KC_0);
}

static bool is_opening_bracket(uint16_t keycode) {
    return keycode == KC_LPRN || keycode == KC_LBRC || keycode == KC_LCBR;
}

sequence_t symbol_magic(uint16_t previous) {
    if (is_letter_or_digit(previous)) return (sequence_t){{KC_SPC, KC_EQL, KC_SPC}};

    // clang-format off
    switch (previous) {
        // Operators
        case KC_SPC:
        case KC_EXLM:
        case KC_EQL:  return (sequence_t){{KC_EQL, KC_SPC}};
        case KC_AMPR: return (sequence_t){{KC_AMPR, KC_SPC}};
        case KC_PIPE: return (sequence_t){{KC_PIPE, KC_SPC}};

        // The next item or block, ")" gets no semicolon because "();" is already an easy roll
        case KC_DQUO: return (sequence_t){{KC_COMM, KC_SPC}};
        case KC_RPRN: return (sequence_t){{KC_SPC, KC_LCBR}};
        case KC_RBRC:
        case KC_RCBR: return (sequence_t){{KC_SCLN}};

        // Pairs, a second tap steps inside
        case KC_LPRN: return (sequence_t){{KC_RPRN}};
        case KC_LBRC: return (sequence_t){{KC_RBRC}};
        case KC_LCBR: return (sequence_t){{KC_RCBR}};

        // On the same finger as the magic key, a double tap is easier
        case KC_ASTR:
        case KC_COMM:
        case KC_PERC:
        case KC_PLUS:
        case KC_TILD: return (sequence_t){{KC_NO}};
    }
    // clang-format on

    // Every other symbol repeats
    return (sequence_t){{is_symbol(previous) ? previous : KC_NO}};
}

// The key a keycode types, shifted symbols included, or KC_NO for anything else.
static uint16_t get_tap_key(uint16_t keycode) {
    if (IS_QK_MOD_TAP(keycode)) return QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    if (IS_QK_LAYER_TAP(keycode)) return QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
    if (IS_QK_BASIC(keycode)) return keycode;
    if (IS_QK_MODS(keycode) && QK_MODS_GET_MODS(keycode) == MOD_LSFT) return keycode;
    return KC_NO;
}

static bool is_modifier_or_hold(uint16_t keycode, keyrecord_t *record) {
    bool is_tap_hold = IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode);
    return IS_MODIFIER_KEYCODE(keycode) || IS_QK_ONE_SHOT_MOD(keycode) ||
           (is_tap_hold && record->tap.count == 0);
}

// Taps a key through the whole pipeline, so caps word and autocorrect see it.
void tap_through_pipeline(uint16_t keycode, keyevent_t event) {
    keyrecord_t record = {.event = event, .tap.count = 1, .keycode = keycode};

    record.event.pressed = true;
    process_record(&record);
    record.event.pressed = false;
    process_record(&record);
}

// Types every key of a sequence and returns the last one, KC_NO when there are no keys.
static uint16_t tap_sequence(sequence_t sequence, keyevent_t event) {
    uint16_t last = KC_NO;

    for (uint8_t i = 0; i < SEQUENCE_LENGTH && sequence.keys[i] != KC_NO; i++) {
        tap_through_pipeline(sequence.keys[i], event);
        last = sequence.keys[i];
    }
    return last;
}

bool process_beryl(uint16_t keycode, keyrecord_t *record, uint16_t magic_keycode,
                   uint16_t symbol_magic_keycode, uint8_t symbol_layer) {
    // The last character typed, which is not always the last key pressed.
    static uint16_t previous   = KC_NO;
    static uint32_t last_press = 0;
    static bool     is_sending = false;

    // Magic has just closed a bracket, so another tap steps inside the pair.
    static bool is_new_pair = false;

    bool is_magic        = keycode == magic_keycode;
    bool is_symbol_magic = keycode == symbol_magic_keycode;
    bool is_any_magic    = is_magic || is_symbol_magic;

    if (is_sending) return true;
    if (is_modifier_or_hold(keycode, record)) return true;
    if (!record->event.pressed) return !is_any_magic;

    bool can_step_inside = is_new_pair;
    is_new_pair          = false;

    // Shortcuts do not type a character to follow up on.
    uint8_t mods = get_mods() | get_weak_mods() | get_oneshot_mods();
    if ((mods & ~MOD_MASK_SHIFT) != 0) {
        previous = KC_NO;
        return !is_any_magic;
    }

    bool is_paused = timer_elapsed32(last_press) > ADAPTIVE_TERM;
    last_press     = timer_read32();

    if (is_any_magic) {
        sequence_t sequence = is_magic          ? magic_key(previous)
                              : can_step_inside ? (sequence_t){{KC_LEFT}}
                                                : symbol_magic(previous);

        is_new_pair = is_symbol_magic && is_opening_bracket(previous);
        is_sending  = true;
        previous    = tap_sequence(sequence, record->event);
        is_sending  = false;
        return false;
    }

    // Capitals are never adapted, so camelCase types as pressed. Weak mods are left out, because
    // caps word sets those and there the usual habits should still work.
    bool     is_shifted = ((get_mods() | get_oneshot_mods()) & MOD_MASK_SHIFT) != 0;
    uint8_t  layer      = get_highest_layer(layer_state);
    uint16_t pressed    = get_tap_key(keycode);
    uint16_t output     = pressed;

    if (!is_paused && !is_shifted) {
        if (layer == 0) output = adaptive_key(previous, pressed);
        if (layer == symbol_layer) output = adaptive_symbol(previous, pressed);
    }

    previous = output;

    if (output == pressed) return true;

    is_sending = true;
    tap_through_pipeline(output, record->event);
    is_sending = false;
    return false;
}
