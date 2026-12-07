/*
 * Keyball44 keymap for gnj
 * Remapのチートシート（keymap_cheatsheet_keyball44.pdf）から書き起こし
 * 物理配置: 右手トラックボール（LAYOUT_right_ball）
 */

#include QMK_KEYBOARD_H

#include "quantum.h"

// Remapの「Macro 0 / Macro 1」の置き換え用。中身は下の process_record_user で定義
//   MY_MAC0: 行末まで削除 / MY_MAC1: 行頭まで削除
enum custom_keycodes {
    MY_MAC0 = KEYBALL_SAFE_RANGE,
    MY_MAC1,
};

// 読みやすさのためのエイリアス
#define SPC_L1  LT(1, KC_SPC)   // タップでSpace、長押しでLayer 1

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

  // Layer 0: 基本（US配列）
  [0] = LAYOUT_right_ball(
    KC_TAB   , KC_Q     , KC_W     , KC_E     , KC_R     , KC_T     ,                    KC_Y     , KC_U     , KC_I     , KC_O     , KC_P     , KC_MINS  ,
    MO(3)    , KC_A     , KC_S     , KC_D     , KC_F     , KC_G     ,                    KC_H     , KC_J     , KC_K     , KC_L     , MO(2)    , KC_QUOT  ,
    KC_LSFT  , KC_Z     , KC_X     , KC_C     , KC_V     , KC_B     ,                    KC_N     , KC_M     , KC_COMM  , KC_DOT   , KC_SLSH  , KC_BSLS  ,
               XXXXXXX  , KC_LGUI  , KC_LCTL  , KC_LALT  , KC_LSFT  ,                    KC_ENT   , SPC_L1   ,                                  MO(3)
  ),

  // Layer 1: 記号・数字（Space長押し）
  [1] = LAYOUT_right_ball(
    XXXXXXX  , XXXXXXX  , KC_LBRC  , KC_RBRC  , XXXXXXX  , XXXXXXX  ,                    XXXXXXX  , KC_7     , KC_8     , KC_9     , KC_PPLS  , KC_PAST  ,
    XXXXXXX  , XXXXXXX  , KC_LPRN  , KC_RPRN  , XXXXXXX  , XXXXXXX  ,                    KC_EQL   , KC_4     , KC_5     , KC_6     , KC_COLN  , KC_SCLN  ,
    XXXXXXX  , XXXXXXX  , KC_LCBR  , KC_RCBR  , XXXXXXX  , XXXXXXX  ,                    KC_0     , KC_1     , KC_2     , KC_3     , XXXXXXX  , KC_GRV   ,
               XXXXXXX  , XXXXXXX  , XXXXXXX  , XXXXXXX  , XXXXXXX  ,                    XXXXXXX  , XXXXXXX  ,                                  XXXXXXX
  ),

  // Layer 2: ファンクションキー・マウスボタン・ページ移動（右手MO(2)）
  [2] = LAYOUT_right_ball(
    XXXXXXX  , KC_F11   , KC_F12   , KC_F13   , KC_F14   , KC_F15   ,                    XXXXXXX  , XXXXXXX  , KC_BTN2  , XXXXXXX  , XXXXXXX  , XXXXXXX  ,
    XXXXXXX  , KC_F6    , KC_F7    , KC_F8    , KC_F9    , KC_F10   ,                    KC_PGUP  , KC_BTN1  , KC_UP    , XXXXXXX  , XXXXXXX  , XXXXXXX  ,
    XXXXXXX  , KC_F1    , KC_F2    , KC_F3    , KC_F4    , KC_F5    ,                    KC_PGDN  , KC_LEFT  , KC_DOWN  , KC_RGHT  , XXXXXXX  , XXXXXXX  ,
               XXXXXXX  , XXXXXXX  , XXXXXXX  , XXXXXXX  , XXXXXXX  ,                    XXXXXXX  , XXXXXXX  ,                                  XXXXXXX
  ),

  // Layer 3: 編集・カーソル・IME切替（MO(3)）
  [3] = LAYOUT_right_ball(
    XXXXXXX  , KC_ESC   , XXXXXXX  , KC_END   , XXXXXXX  , XXXXXXX  ,                    XXXXXXX  , MY_MAC1  , XXXXXXX  , XXXXXXX  , KC_UP    , XXXXXXX  ,
    XXXXXXX  , KC_HOME  , XXXXXXX  , KC_DEL   , KC_RGHT  , KC_ENT   ,                    KC_BSPC  , XXXXXXX  , MY_MAC0  , XXXXXXX  , XXXXXXX  , XXXXXXX  ,
    XXXXXXX  , XXXXXXX  , XXXXXXX  , XXXXXXX  , XXXXXXX  , KC_LEFT  ,                    KC_DOWN  , KC_ENT   , XXXXXXX  , XXXXXXX  , XXXXXXX  , XXXXXXX  ,
               XXXXXXX  , XXXXXXX  , KC_LNG2  , KC_LGUI  , XXXXXXX  ,                    XXXXXXX  , KC_LNG1  ,                                  XXXXXXX
  ),
};
// clang-format on

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case MY_MAC0:
            if (record->event.pressed) {
                // カーソルから行末まで削除（Emacs の Ctrl+K 風）: Shift+End → Del
                tap_code16(S(KC_END));
                tap_code(KC_DEL);
            }
            return false;
        case MY_MAC1:
            if (record->event.pressed) {
                // カーソルから行頭まで削除: Shift+Home → Del
                tap_code16(S(KC_HOME));
                tap_code(KC_DEL);
            }
            return false;
    }
    return true;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    // 公式viaキーマップと同じ: Layer 3の間はボールがスクロールになる
    keyball_set_scroll_mode(get_highest_layer(state) == 3);
    return state;
}

#ifdef OLED_ENABLE

#    include "lib/oledkit/oledkit.h"

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}
#endif
