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
# Opcoes de TOUCHPAD_SIDE: none | combined | right | left
# Opcoes de TOUCHPAD_ROTATION: 0 | 90 | 180 | 270
TOUCHPAD_SIDE ?= combined
TOUCHPAD_ROTATION ?= 270

ifneq ($(strip $(TOUCHPAD_SIDE)),none)
    POINTING_DEVICE_ENABLE = yes
    POINTING_DEVICE_DRIVER = azoteq_iqs5xx
    ifeq ($(strip $(TOUCHPAD_SIDE)),right)
        OPT_DEFS += -DTERGO_TOUCHPAD_RIGHT
    else ifeq ($(strip $(TOUCHPAD_SIDE)),left)
        OPT_DEFS += -DTERGO_TOUCHPAD_LEFT
    else ifeq ($(strip $(TOUCHPAD_SIDE)),combined)
        OPT_DEFS += -DTERGO_TOUCHPAD_COMBINED
    else
        $(error TOUCHPAD_SIDE invalido: "$(TOUCHPAD_SIDE)". Use none, combined, right ou left)
    endif
    OPT_DEFS += -DTERGO_TOUCHPAD_ROTATION=$(strip $(TOUCHPAD_ROTATION))
endif

LTO_ENABLE = no # Can be changed to "yes" if having problems with no remaining space in controller

ENCODER_ENABLE = yes
ENCODER_MAP_ENABLE = yes

SRC += ./oled.c
SRC += ./art/moon_tergo.c
