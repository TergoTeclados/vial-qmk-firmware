OLED_ENABLE = yes # CONFIG-ME "yes" or "no" depending if you have oleds
RGB_MATRIX_ENABLE = yes # CONFIG-ME "yes" or "no" depending if you have RGB
VIALRGB_ENABLE = yes # CONFIG-ME "yes" or "no" depending if you have RGB

VIA_ENABLE = yes
VIAL_ENABLE = yes
#VIAL_INSECURE = yes #https://get.vial.today/docs/security.html#vial-security-notes

# RGB config
RGBLIGHT_ENABLE = no # should be "no" if RGB_MATRIX_ENABLE is "yes". Tergo Sofle was not tested with this. ToDo
RGB_MATRIX_DRIVER=ws2812

# Other functionalities
CAPS_WORD_ENABLE = yes
MOUSEKEY_ENABLE = yes
EXTRAKEY_ENABLE = yes
CONSOLE_ENABLE = no
NKRO_ENABLE = yes

# Touchpad Azoteq TPS43 (IQS572 via I2C nos pinos do slot OLED)
POINTING_DEVICE_ENABLE = yes
POINTING_DEVICE_DRIVER = azoteq_iqs5xx

LTO_ENABLE = no # Can be changed to "yes" if having problems with no remaining space in controller

ENCODER_ENABLE = yes
ENCODER_MAP_ENABLE = yes

SRC += ./oled.c
SRC += ./art/moon_tergo.c
