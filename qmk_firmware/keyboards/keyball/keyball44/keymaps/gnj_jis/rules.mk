# Remap(VIA)は使わず、keymap.c を唯一の設定元にする
VIA_ENABLE = no

RGBLIGHT_ENABLE = yes
OLED_ENABLE = yes

# Shift を押したときの文字を US 配列と同じにするため（keymap.c の key_overrides）
KEY_OVERRIDE_ENABLE = yes
