/*
 * Keyball44 keymap for gnj — Windows側を「日本語キーボード（JIS配列）」にして使う版
 *
 * 方針:
 *   - 配置も、Shift を押したときに出る文字も、US版（gnj）とまったく同じにする
 *   - 各キーは JIS 配列で同じ文字が出る JP_ キーコードで書く
 *   - Shift を押したときに JIS 配列だと別の文字になるキー（Shift+2 = " など）は、
 *     QMK の Key Override 機能で US 配列と同じ文字に差し替える（下の key_overrides）
 */

#include QMK_KEYBOARD_H

#include "quantum.h"
#include "keymap_japanese.h"

enum custom_keycodes {
    MY_MAC0 = KEYBALL_SAFE_RANGE,  // 行末まで削除（Shift+End → Del）
    MY_MAC1,                       // 行頭まで削除（Shift+Home → Del）
};

#define SPC_L1  LT(1, KC_SPC)   // タップでSpace、長押しでLayer 1

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

  // Layer 0: 基本
  //   \ は JP_YEN（Windows のJIS配列では \ が入力され、Shiftで | になる）
  [0] = LAYOUT_right_ball(
    KC_TAB   , KC_Q     , KC_W     , KC_E     , KC_R     , KC_T     ,                    KC_Y     , KC_U     , KC_I     , KC_O     , KC_P     , JP_MINS  ,
    MO(3)    , KC_A     , KC_S     , KC_D     , KC_F     , KC_G     ,                    KC_H     , KC_J     , KC_K     , KC_L     , MO(2)    , JP_QUOT  ,
    KC_LSFT  , KC_Z     , KC_X     , KC_C     , KC_V     , KC_B     ,                    KC_N     , KC_M     , JP_COMM  , JP_DOT   , JP_SLSH  , JP_YEN   ,
               XXXXXXX  , KC_LGUI  , KC_LCTL  , KC_LALT  , KC_LSFT  ,                    KC_ENT   , SPC_L1   ,                                  MO(3)
  ),

  // Layer 1: 記号・数字（Space長押し）
  //   Shift+数字は US 配列と同じ記号になる（key_overrides で差し替え）
  [1] = LAYOUT_right_ball(
    XXXXXXX  , XXXXXXX  , JP_LBRC  , JP_RBRC  , XXXXXXX  , XXXXXXX  ,                    XXXXXXX  , KC_7     , KC_8     , KC_9     , KC_PPLS  , KC_PAST  ,
    XXXXXXX  , XXXXXXX  , JP_LPRN  , JP_RPRN  , XXXXXXX  , XXXXXXX  ,                    JP_EQL   , KC_4     , KC_5     , KC_6     , JP_COLN  , JP_SCLN  ,
    XXXXXXX  , XXXXXXX  , JP_LCBR  , JP_RCBR  , XXXXXXX  , XXXXXXX  ,                    KC_0     , KC_1     , KC_2     , KC_3     , XXXXXXX  , JP_GRV   ,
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

// ---- Shift を押したときの文字を US 配列と同じにする（Key Override） ----
// JIS 配列で Shift を押すと US 配列と違う文字になるキーだけを書く。
// 書いていないキー（Shift+1 = ! 、Shift+, = < など）は JIS 配列でも同じ文字になる。
const key_override_t shift_2    = ko_make_basic(MOD_MASK_SHIFT, KC_2,    JP_AT);    // Shift+2 → @
const key_override_t shift_6    = ko_make_basic(MOD_MASK_SHIFT, KC_6,    JP_CIRC);  // Shift+6 → ^
const key_override_t shift_7    = ko_make_basic(MOD_MASK_SHIFT, KC_7,    JP_AMPR);  // Shift+7 → &
const key_override_t shift_8    = ko_make_basic(MOD_MASK_SHIFT, KC_8,    JP_ASTR);  // Shift+8 → *
const key_override_t shift_9    = ko_make_basic(MOD_MASK_SHIFT, KC_9,    JP_LPRN);  // Shift+9 → (
const key_override_t shift_0    = ko_make_basic(MOD_MASK_SHIFT, KC_0,    JP_RPRN);  // Shift+0 → )
const key_override_t shift_mins = ko_make_basic(MOD_MASK_SHIFT, JP_MINS, JP_UNDS);  // Shift+- → _
const key_override_t shift_quot = ko_make_basic(MOD_MASK_SHIFT, JP_QUOT, JP_DQUO);  // Shift+' → "
const key_override_t shift_eql  = ko_make_basic(MOD_MASK_SHIFT, JP_EQL,  JP_PLUS);  // Shift+= → +
const key_override_t shift_scln = ko_make_basic(MOD_MASK_SHIFT, JP_SCLN, JP_COLN);  // Shift+; → :
const key_override_t shift_coln = ko_make_basic(MOD_MASK_SHIFT, JP_COLN, JP_COLN);  // Shift+: → :
const key_override_t shift_grv  = ko_make_basic(MOD_MASK_SHIFT, JP_GRV,  JP_TILD);  // Shift+` → ~

// QMK 0.22 の書き方（最後に NULL を置く）
const key_override_t **key_overrides = (const key_override_t *[]){
    &shift_2, &shift_6, &shift_7, &shift_8, &shift_9, &shift_0,
    &shift_mins, &shift_quot, &shift_eql, &shift_scln, &shift_coln, &shift_grv,
    NULL
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        switch (keycode) {
            case MY_MAC0:
            case MY_MAC1:
                return false;
        }
        return true;
    }

    switch (keycode) {
        case MY_MAC0:
            // カーソルから行末まで削除（Emacs の Ctrl+K 風）: Shift+End → Del
            tap_code16(S(KC_END));
            tap_code(KC_DEL);
            return false;
        case MY_MAC1:
            // カーソルから行頭まで削除: Shift+Home → Del
            tap_code16(S(KC_HOME));
            tap_code(KC_DEL);
            return false;
    }
    return true;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    // Layer 3の間はボールがスクロールになる（公式viaキーマップと同じ）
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
