/*
Copyright 2023 Morgan Venable @_claussen

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "../keymap_support.c"
#include "keycodes.h"
#include "quantum_keycodes.h"
#include QMK_KEYBOARD_H
#include <stdbool.h>
#include <stdint.h>
#include "svalboard.h"

layer_state_t default_layer_state_set_user(layer_state_t state) {
  sval_set_active_layer(0, false);
  return state;
}

layer_state_t layer_state_set_user(layer_state_t state) {
  sval_set_active_layer(get_highest_layer(state), false);
  return state;
}

enum layer {
    NORMAL,
    NAVIGATION,
    NUMBERS,
    SYMBOLS,
    FUNC,
    BOARD_CONFIG = MH_AUTO_BUTTONS_LAYER - 1,
    MBO = MH_AUTO_BUTTONS_LAYER,
};

#if __has_include("keymap_all.h")
#include "keymap_all.h"
#else
int sval_macro_size = 0;
uint8_t sval_macros[] = {0};
const uint16_t PROGMEM keymaps[DYNAMIC_KEYMAP_LAYER_COUNT][MATRIX_ROWS][MATRIX_COLS] = {
    [NORMAL] = LAYOUT(
        /*     Center                 North                  East                   South                  West                   Double */
        /*R1*/ RSFT_T(KC_J),          KC_U,                  KC_QUOTE,              KC_M,                  KC_H,                  KC_NO,
        /*R2*/ RCTL_T(KC_K),          KC_I,                  LSFT(KC_SCLN),         KC_COMMA,              KC_Y,                  KC_NO,
        /*R3*/ RALT_T(KC_L),          KC_O,                  KC_ESCAPE,             KC_DOT,                KC_N,                  KC_NO,
        /*R4*/ RGUI_T(KC_SCLN),       KC_P,                  KC_BSLS,               KC_SLASH,              KC_EQUAL,              KC_NO,
        /*L1*/ LSFT_T(KC_F),          KC_R,                  KC_G,                  KC_V,                  LSFT(KC_QUOTE),        KC_NO,
        /*L2*/ LCTL_T(KC_D),          KC_E,                  KC_T,                  KC_C,                  KC_SCLN,               KC_NO,
        /*L3*/ LALT_T(KC_S),          KC_W,                  KC_B,                  KC_X,                  KC_ESCAPE,             KC_NO,
        /*L4*/ LGUI_T(KC_A),          KC_Q,                  KC_LBRC,               KC_Z,                  KC_DELETE,             KC_NO,
        /*     Down                   Pad                    Up                     Nail                   Knuckle                DoubleDown */
        /*RT*/ MO(NUMBERS),           KC_BSPC,               KC_DELETE,             LT(SYMBOLS, KC_ENTER), KC_NO,                 TG(MBO),
        /*LT*/ LT(NAVIGATION, KC_NO), KC_SPACE,              MO(MBO),               KC_TAB,                KC_ESCAPE,             TG(MBO)
    ),

    [NAVIGATION] = LAYOUT(
        /*     Center                 North                  East                   South                  West                   Double */
        /*R1*/ KC_LSFT,               KC_UP,                 KC_RIGHT,              KC_DOWN,               KC_LEFT,               KC_NO,
        /*R2*/ KC_LCTL,               KC_NO,                 KC_END,                KC_NO,                 KC_HOME,               KC_NO,
        /*R3*/ KC_F9,                 KC_NO,                 KC_NO,                 KC_LGUI,               KC_INSERT,             KC_NO,
        /*R4*/ KC_PAUSE,              KC_PGUP,               KC_NO,                 KC_PGDN,               KC_F11,                KC_NO,
        /*L1*/ KC_LSFT,               KC_UP,                 KC_RIGHT,              KC_DOWN,               KC_LEFT,               KC_NO,
        /*L2*/ KC_LCTL,               KC_NO,                 KC_END,                KC_NO,                 KC_HOME,               KC_NO,
        /*L3*/ KC_LALT,               KC_NO,                 KC_NO,                 KC_NO,                 KC_ESCAPE,             KC_NO,
        /*L4*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_LGUI,               KC_DELETE,             KC_NO,
        /*     Down                   Pad                    Up                     Nail                   Knuckle                DoubleDown */
        /*RT*/ KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS,
        /*LT*/ KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS
    ),

    [NUMBERS] = LAYOUT(
        /*     Center                 North                  East                   South                  West                   Double */
        /*R1*/ KC_LSFT,               LSFT(KC_EQUAL),        LSFT(KC_6),            KC_MINUS,              LSFT(KC_MINUS),        KC_NO,
        /*R2*/ KC_LCTL,               KC_TRNS,               KC_TRNS,               KC_COMMA,              KC_TRNS,               KC_NO,
        /*R3*/ KC_LALT,               KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_NO,
        /*R4*/ KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_LCTL,               KC_TRNS,               KC_NO,
        /*L1*/ KC_6,                  KC_9,                  LSFT(KC_8),            KC_3,                  KC_TRNS,               KC_NO,
        /*L2*/ KC_5,                  KC_8,                  LSFT(KC_2),            KC_2,                  LSFT(KC_SCLN),         KC_NO,
        /*L3*/ KC_4,                  KC_7,                  LSFT(KC_BSLS),         KC_1,                  KC_EQUAL,              KC_NO,
        /*L4*/ KC_GRAVE,              LSFT(KC_5),            KC_TRNS,               LSFT(KC_SCLN),         KC_TRNS,               KC_NO,
        /*     Down                   Pad                    Up                     Nail                   Knuckle                DoubleDown */
        /*RT*/ KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS,
        /*LT*/ KC_TRNS,               KC_0,                  KC_TRNS,               KC_TRNS,               KC_TRNS,               KC_TRNS
    ),

    [SYMBOLS] = LAYOUT(
        /*     Center                 North                  East                   South                  West                   Double */
        /*R1*/ KC_LSFT,               KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*R2*/ KC_LCTL,               KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*R3*/ KC_LALT,               KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*R4*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*L1*/ LSFT(KC_EQUAL),        LSFT(KC_2),            LSFT(KC_RBRC),         LSFT(KC_6),            LSFT(KC_LBRC),         KC_NO,
        /*L2*/ KC_MINUS,              LSFT(KC_5),            KC_RBRC,               LSFT(KC_3),            KC_LBRC,               KC_NO,
        /*L3*/ KC_NO,                 LSFT(KC_4),            KC_BSLS,               LSFT(KC_1),            KC_EQUAL,              KC_NO,
        /*L4*/ LSFT(KC_GRAVE),        LSFT(KC_8),            KC_NO,                 KC_SCLN,               KC_NO,                 KC_NO,
        /*     Down                   Pad                    Up                     Nail                   Knuckle                DoubleDown */
        /*RT*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*LT*/ LSFT(KC_MINUS),        LSFT(KC_9),            KC_NO,                 LSFT(KC_0),            KC_NO,                 KC_NO
    ),

    [FUNC] = LAYOUT(
        /*     Center                 North                  East                   South                  West                   Double */
        /*R1*/ KC_LSFT,               KC_F14,                KC_NO,                 KC_F13,                KC_NO,                 KC_NO,
        /*R2*/ KC_LCTL,               KC_F16,                KC_NO,                 KC_F15,                KC_NO,                 KC_NO,
        /*R3*/ KC_LALT,               KC_F18,                KC_NO,                 KC_F17,                KC_NO,                 KC_NO,
        /*R4*/ KC_F19,                KC_F20,                KC_NO,                 KC_LGUI,               KC_NO,                 KC_NO,
        /*L1*/ KC_F6,                 KC_F9,                 KC_NO,                 KC_F3,                 KC_NO,                 KC_NO,
        /*L2*/ KC_F5,                 KC_F8,                 KC_NO,                 KC_F2,                 KC_NO,                 KC_NO,
        /*L3*/ KC_F4,                 KC_F7,                 KC_NO,                 KC_F1,                 KC_NO,                 KC_NO,
        /*L4*/ KC_F11,                KC_F12,                KC_NO,                 KC_F10,                KC_NO,                 KC_NO,
        /*     Down                   Pad                    Up                     Nail                   Knuckle                DoubleDown */
        /*RT*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*LT*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO
    ),

    [BOARD_CONFIG] = LAYOUT(
        /*     Center                 North                  East                   South                  West                   Double */
        /*R1*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*R2*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*R3*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*R4*/ KC_NO,                 SV_RIGHT_DPI_INC,      KC_NO,                 SV_RIGHT_DPI_DEC,      KC_NO,                 KC_NO,
        /*L1*/ DF(13),                KC_NO,                 KC_NO,                 DF(NORMAL),            KC_NO,                 KC_NO,
        /*L2*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*L3*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*L4*/ SV_LEFT_SCROLL_TOGGLE, SV_LEFT_DPI_INC,       KC_NO,                 SV_LEFT_DPI_DEC,       KC_NO,                 KC_NO,
        /*     Down                   Pad                    Up                     Nail                   Knuckle                DoubleDown */
        /*RT*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*LT*/ KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO
    ),

    [MBO] = LAYOUT(
        /*     Center                 North                  East                   South                  West                   Double */
        /*R1*/ KC_LSFT,               SV_RIGHT_DPI_INC,      KC_WFWD,               SV_RIGHT_DPI_DEC,      KC_WBAK,               KC_NO,
        /*R2*/ KC_LCTL,               KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*R3*/ KC_LALT,               KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,                 KC_NO,
        /*R4*/ KC_LGUI,               KC_NO,                 KC_NO,                 SV_SCROLL_HOLD,        KC_NO,                 KC_NO,
        /*L1*/ KC_LSFT,               SV_LEFT_DPI_INC,       KC_NO,                 SV_LEFT_DPI_DEC,       KC_NO,                 KC_NO,
        /*L2*/ KC_LCTL,               KC_NO,                 KC_NO,                 SV_SNIPER_2,           KC_NO,                 KC_NO,
        /*L3*/ KC_LALT,               KC_NO,                 KC_NO,                 SV_SNIPER_3,           KC_NO,                 KC_NO,
        /*L4*/ KC_LGUI,               KC_NO,                 KC_NO,                 SV_SNIPER_5,           KC_NO,                 KC_NO,
        /*     Down                   Pad                    Up                     Nail                   Knuckle                DoubleDown */
        /*RT*/ TO(NORMAL),            KC_BTN1,               KC_NO,                 KC_BTN2,               KC_BTN3,               KC_TRNS,
        /*LT*/ TO(NORMAL),            KC_BTN1,               SV_SCROLL_HOLD,        KC_BTN2,               KC_BTN3,               KC_TRNS
    ),
};
#endif

void keyboard_post_init_user(void) {
  // Customise these values if you need to debug the matrix
  //debug_enable=true;
  //debug_matrix=true;
  //debug_keyboard=true;
  //debug_mouse=true;

#if __has_include("keymap_all.h")
  if (fresh_install) {
    sval_init_defaults();
  }
#endif
}
