/*
 * Keyball44 keymap for gnj — Windows側を「日本語キーボード（JIS配列）」にして使う版
 *
 * 方針:
 *   - 配置はUS版（gnj）と同じ。各キーで出る文字も同じになるよう JP_ キーコードで書く
 *   - Shift+数字 は JIS配列どおり（Shift+2 = "、Shift+7 = '、Shift+8 = ( など）
 *   - 数字以外の記号キーは、Shiftを押したときもUS版と同じ文字が出るようにしている
 *     （例: Shift+- は _ 、Shift+' は "）。そのためのキーは U_ で始まる独自キー
 */

#include QMK_KEYBOARD_H

#include "quantum.h"
#include "keymap_japanese.h"

enum custom_keycodes {
    MY_MAC0 = KEYBALL_SAFE_RANGE,  // 行末まで削除（Shift+End → Del）
    MY_MAC1,                       // 行頭まで削除（Shift+Home → Del）
    // Shift時の文字をUS版と同じにする記号キー
    U_MINS,  // -  / Shift: _
    U_QUOT,  // '  / Shift: "
    U_EQL,   // =  / Shift: +
    U_SCLN,  // ;  / Shift: :
    U_COLN,  // :  / Shift: :
    U_GRV,   // `  / Shift: ~
};

#define SPC_L1  LT(1, KC_SPC)   // タップでSpace、長押しでLayer 1

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

  // Layer 0: 基本
  //   \ は JP_YEN（Windows のJIS配列では \ が入力され、Shiftで | になる）
  [0] = LAYOUT_right_ball(
    KC_TAB   , KC_Q     , KC_W     , KC_E     , KC_R     , KC_T     ,                    KC_Y     , KC_U     , KC_I     , KC_O     , KC_P     , U_MINS   ,
    MO(3)    , KC_A     , KC_S     , KC_D     , KC_F     , KC_G     ,                    KC_H     , KC_J     , KC_K     , KC_L     , MO(2)    , U_QUOT   ,
    KC_LSFT  , KC_Z     , KC_X     , KC_C     , KC_V     , KC_B     ,                    KC_N     , KC_M     , JP_COMM  , JP_DOT   , JP_SLSH  , JP_YEN   ,
               XXXXXXX  , KC_LGUI  , KC_LCTL  , KC_LALT  , KC_LSFT  ,                    KC_ENT   , SPC_L1   ,                                  MO(3)
  ),

  // Layer 1: 記号・数字（Space長押し）
  //   数字は KC_1 などのまま → Shift+数字はJIS配列の記号になる
  [1] = LAYOUT_right_ball(
    XXXXXXX  , XXXXXXX  , JP_LBRC  , JP_RBRC  , XXXXXXX  , XXXXXXX  ,                    XXXXXXX  , KC_7     , KC_8     , KC_9     , KC_PPLS  , KC_PAST  ,
    XXXXXXX  , XXXXXXX  , JP_LPRN  , JP_RPRN  , XXXXXXX  , XXXXXXX  ,                    U_EQL    , KC_4     , KC_5     , KC_6     , U_COLN   , U_SCLN   ,
    XXXXXXX  , XXXXXXX  , JP_LCBR  , JP_RCBR  , XXXXXXX  , XXXXXXX  ,                    KC_0     , KC_1     , KC_2     , KC_3     , XXXXXXX  , U_GRV    ,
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

// Shiftの有無で別の文字を送る（Shiftが押されていれば一時的に外してから shifted を送る）
static void tap_shift_aware(uint16_t normal, uint16_t shifted) {
    const uint8_t mods = get_mods();
    if (mods & MOD_MASK_SHIFT) {
        del_mods(MOD_MASK_SHIFT);
        tap_code16(shifted);
        set_mods(mods);
    } else {
        tap_code16(normal);
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        switch (keycode) {
            case MY_MAC0 ... U_GRV:
                return false;
        }
        return true;
    }

    switch (keycode) {
        case U_MINS: tap_shift_aware(JP_MINS, JP_UNDS); return false;
        case U_QUOT: tap_shift_aware(JP_QUOT, JP_DQUO); return false;
        case U_EQL:  tap_shift_aware(JP_EQL,  JP_PLUS); return false;
        case U_SCLN: tap_shift_aware(JP_SCLN, JP_COLN); return false;
        case U_COLN: tap_shift_aware(JP_COLN, JP_COLN); return false;
        case U_GRV:  tap_shift_aware(JP_GRV,  JP_TILD); return false;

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
