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

#pragma once

#include QMK_KEYBOARD_H

/* Beryl:
 * magic and adaptive keys for the layout, see beryl.jsonc in mana2 */

// Adaptive keys go back to normal after a pause (ms), e.g. so "n" "." is still a dot.
#ifndef ADAPTIVE_TERM
#    define ADAPTIVE_TERM 1000
#endif

// Up to three keys typed in a row, KC_NO where there are fewer.
#define SEQUENCE_LENGTH 3

typedef struct {
    uint16_t keys[SEQUENCE_LENGTH];
} sequence_t;

// What the magic key types after `previous`, or no keys when it types nothing.
sequence_t magic_key(uint16_t previous);

// What `pressed` types after `previous`. Each rule is a swap, so no letter pair is untypeable.
uint16_t adaptive_key(uint16_t previous, uint16_t pressed);

// The same for the symbol layer.
uint16_t adaptive_symbol(uint16_t previous, uint16_t pressed);

// What the magic key of the symbol layer types after `previous`.
sequence_t symbol_magic(uint16_t previous);

// Taps a key through the whole pipeline, so caps word and autocorrect see it.
void tap_through_pipeline(uint16_t keycode, keyevent_t event);

// Call from process_record_user.
bool process_beryl(uint16_t keycode, keyrecord_t *record, uint16_t magic_keycode,
                   uint16_t symbol_magic_keycode, uint8_t symbol_layer);
