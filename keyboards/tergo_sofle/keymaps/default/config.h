/* Copyright 2024 Tergo Teclados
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

#define SELECT_SOFT_SERIAL_SPEED 3

#ifdef VIAL_ENABLE
// Vial Support

#define VIAL_KEYBOARD_UID { 0x05, 0xCD, 0x9F, 0x8A, 0xF4, 0xDF, 0xDE, 0xB2 }

#ifndef VIAL_INSECURE
#define VIAL_UNLOCK_COMBO_ROWS { 0, 0}
#define VIAL_UNLOCK_COMBO_COLS { 0, 1}
#endif

#endif

#define DYNAMIC_KEYMAP_LAYER_COUNT 16

//#define BOTH_SHIFTS_TURNS_ON_CAPS_WORD

#ifndef VIAL_ENABLE
    #define HOLD_ON_OTHER_KEY_PRESS_PER_KEY
    #define TAPPING_TERM_PER_KEY
    #define PERMISSIVE_HOLD_PER_KEY
#endif

#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_LED_STATE_ENABLE
// Sincronizacao de OLED via RPC proprio (SYNC_OLED_STATE) em vez de SPLIT_OLED_ENABLE.
// O SPLIT_OLED_ENABLE nativo envia is_oled_on() do master: se o master nao tiver OLED
// (por exemplo, usando touchpad ou sem tela), ele envia false e apaga o OLED do slave.
#define OLED_TIMEOUT 60000 //ms
// Era 0 originalmente. Na família SSD1315 a corrente dos segmentos é proporcional
// ao contraste sem offset, ou seja, contraste 0 apaga o painel por completo.
// No SSD1306 original o mesmo 0 ainda rende uma imagem fraca, mas visível.
#define OLED_BRIGHTNESS 1

#define RGB_MATRIX_TIMEOUT 90000 //ms
#define RGB_DISABLE_WHEN_USB_SUSPENDED
// ATENÇÃO: não aumentar.
// Sujeito a perda de garantia. Pode causar danos na placa controladora.
// Valores maiores excedem o limite da placa controladora.
#define RGB_MATRIX_MAXIMUM_BRIGHTNESS 110 // Não aumentar. Pode diminuir.
// Cycle Up Down. No OLED esse modo aparece como 14.
// 31 e o menor valor que o OLED mostra como 12%: (velocidade * 100) / 255.
#define RGB_MATRIX_DEFAULT_SPD 31
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_CYCLE_UP_DOWN

// Mouse key speed and acceleration.
#undef MOUSEKEY_DELAY
#define MOUSEKEY_DELAY          0
#undef MOUSEKEY_INTERVAL
#define MOUSEKEY_INTERVAL       16
#undef MOUSEKEY_WHEEL_DELAY
#define MOUSEKEY_WHEEL_DELAY    0
#undef MOUSEKEY_MAX_SPEED
#define MOUSEKEY_MAX_SPEED      5
#undef MOUSEKEY_TIME_TO_MAX
#define MOUSEKEY_TIME_TO_MAX    32

/* By default left side is selected as master,
see https://docs.qmk.fm/#/feature_split_keyboard?id=setting-handedness
for more options. */

#if defined(KEYBOARD_tergo_sofle_rev0) || defined(KEYBOARD_tergo_sofle_rev1)
// Add RGB underglow and top facing lighting

#ifdef KEYBOARD_tergo_sofle_rev0
    #define WS2812_DI_PIN D3
    #define RGBLED_NUM 70
    #define RGBLED_SPLIT { 35, 35 } // 29 backlight + 6 underglow (per side)
#endif

#ifdef KEYBOARD_tergo_sofle_rev1
    #define WS2812_DI_PIN D4
    #define RGBLED_NUM 72
    #define RGBLED_SPLIT { 36, 36 } // 30 backlight + 6 underglow (per side)
#endif

#ifdef RGB_MATRIX_ENABLE
    #define RGB_MATRIX_LED_COUNT RGBLED_NUM
    #define RGB_MATRIX_SPLIT RGBLED_SPLIT
    #define SPLIT_TRANSPORT_MIRROR

    // RGB effects
    #define ENABLE_RGB_MATRIX_SOLID_COLOR     // Static single hue, no speed support
    #define ENABLE_RGB_MATRIX_ALPHAS_MODS         // Static dual hue, speed is hue for secondary hue
    #define ENABLE_RGB_MATRIX_GRADIENT_UP_DOWN    // Static gradient top to bottom, speed controls how much gradient changes
    #define ENABLE_RGB_MATRIX_GRADIENT_LEFT_RIGHT    // Static gradient left to right, speed controls how much gradient changes
    #define ENABLE_RGB_MATRIX_BREATHING           // Single hue brightness cycling animation
    #define ENABLE_RGB_MATRIX_BAND_SAT        // Single hue band fading saturation scrolling left to right
    #define ENABLE_RGB_MATRIX_BAND_VAL        // Single hue band fading brightness scrolling left to right
    #define ENABLE_RGB_MATRIX_BAND_PINWHEEL_SAT   // Single hue 3 blade spinning pinwheel fades saturation
    #define ENABLE_RGB_MATRIX_BAND_PINWHEEL_VAL   // Single hue 3 blade spinning pinwheel fades brightness
    #define ENABLE_RGB_MATRIX_BAND_SPIRAL_SAT     // Single hue spinning spiral fades saturation
    #define ENABLE_RGB_MATRIX_BAND_SPIRAL_VAL     // Single hue spinning spiral fades brightness
    #define ENABLE_RGB_MATRIX_CYCLE_ALL           // Full keyboard solid hue cycling through full gradient
    #define ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT    // Full gradient scrolling left to right
    #define ENABLE_RGB_MATRIX_CYCLE_UP_DOWN       // Full gradient scrolling top to bottom
    #define ENABLE_RGB_MATRIX_CYCLE_OUT_IN        // Full gradient scrolling out to in
    #define ENABLE_RGB_MATRIX_CYCLE_OUT_IN_DUAL   // Full dual gradients scrolling out to in
    #define ENABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON  // Full gradient Chevron shapped scrolling left to right
    #define ENABLE_RGB_MATRIX_CYCLE_PINWHEEL      // Full gradient spinning pinwheel around center of keyboard
    #define ENABLE_RGB_MATRIX_CYCLE_SPIRAL        // Full gradient spinning spiral around center of keyboard
    #define ENABLE_RGB_MATRIX_DUAL_BEACON         // Full gradient spinning around center of keyboard
    #define ENABLE_RGB_MATRIX_RAINBOW_BEACON      // Full tighter gradient spinning around center of keyboard
    #define ENABLE_RGB_MATRIX_RAINBOW_PINWHEELS   // Full dual gradients spinning two halfs of keyboard
    #define ENABLE_RGB_MATRIX_FLOWER_BLOOMING     // Full tighter gradient of first half scrolling left to right and second half scrolling right to left
    #define ENABLE_RGB_MATRIX_RAINDROPS           // Randomly changes a single key's hue
    #define ENABLE_RGB_MATRIX_JELLYBEAN_RAINDROPS // Randomly changes a single key's hue and saturation
    #define ENABLE_RGB_MATRIX_HUE_BREATHING       // Hue shifts up a slight ammount at the same time, then shifts back
    #define ENABLE_RGB_MATRIX_HUE_PENDULUM       // Hue shifts up a slight ammount in a wave to the right, then back to the left
    #define ENABLE_RGB_MATRIX_HUE_WAVE            // Hue shifts up a slight ammount and then back down in a wave to the right
    #define ENABLE_RGB_MATRIX_PIXEL_FRACTAL       // Single hue fractal filled keys pulsing horizontally out to edges
    #define ENABLE_RGB_MATRIX_PIXEL_FLOW          // Pulsing RGB flow along LED wiring with random hues
    #define ENABLE_RGB_MATRIX_PIXEL_RAIN          // Randomly light keys with random hues
    #define ENABLE_RGB_MATRIX_TYPING_HEATMAP      // How hot is your WPM!
    #define ENABLE_RGB_MATRIX_DIGITAL_RAIN        // That famous computer simulation
    #define ENABLE_RGB_MATRIX_SOLID_REACTIVE_SIMPLE   // Pulses keys hit to hue & value then fades value out
    #define ENABLE_RGB_MATRIX_SOLID_REACTIVE      // Static single hue, pulses keys hit to shifted hue then fades to current hue
    #define ENABLE_RGB_MATRIX_SOLID_REACTIVE_WIDE       // Hue & value pulse near a single key hit then fades value out
    #define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTIWIDE  // Hue & value pulse near multiple key hits then fades value out
    #define ENABLE_RGB_MATRIX_SOLID_REACTIVE_CROSS      // Hue & value pulse the same column and row of a single key hit then fades value out
    #define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTICROSS // Hue & value pulse the same column and row of multiple key hits then fades value out
    #define ENABLE_RGB_MATRIX_SOLID_REACTIVE_NEXUS      // Hue & value pulse away on the same column and row of a single key hit then fades value out
    #define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTINEXUS // Hue & value pulse away on the same column and row of multiple key hits then fades value out
    #define ENABLE_RGB_MATRIX_SPLASH              // Full gradient & value pulse away from a single key hit then fades value out
    #define ENABLE_RGB_MATRIX_MULTISPLASH         // Full gradient & value pulse away from multiple key hits then fades value out
    #define ENABLE_RGB_MATRIX_SOLID_SPLASH        // Hue & value pulse away from a single key hit then fades value out
    #define ENABLE_RGB_MATRIX_SOLID_MULTISPLASH   // Hue & value pulse away from multiple key hits then fades value out
    #define ENABLE_RGB_MATRIX_STARLIGHT           // LEDs turn on and off at random at varying brightness, maintaining user set color
    #define ENABLE_RGB_MATRIX_STARLIGHT_DUAL_HUE  // LEDs turn on and off at random at varying brightness, modifies user set hue by +- 30
    #define ENABLE_RGB_MATRIX_STARLIGHT_DUAL_SAT  // LEDs turn on and off at random at varying brightness, modifies user set saturation by +- 30
    #define ENABLE_RGB_MATRIX_RIVERFLOW           // Modification to breathing animation, offset's animation depending on key location to simulate a river flowing
#else
    #ifdef RGBLIGHT_ENABLE
    #define RGBLIGHT_EFFECT_BREATHING
    #define RGBLIGHT_EFFECT_RAINBOW_MOOD
    #define RGBLIGHT_EFFECT_RAINBOW_SWIRL
    #define RGBLIGHT_EFFECT_SNAKE
    #define RGBLIGHT_EFFECT_KNIGHT
    #define RGBLIGHT_EFFECT_CHRISTMAS
    #define RGBLIGHT_EFFECT_STATIC_GRADIENT
    #define RGBLIGHT_EFFECT_RGB_TEST
    #define RGBLIGHT_EFFECT_ALTERNATING
    #define RGBLIGHT_EFFECT_TWINKLE
    #define RGBLIGHT_LIMIT_VAL 120
    #define RGBLIGHT_HUE_STEP 10
    #define RGBLIGHT_SAT_STEP 17
    #define RGBLIGHT_VAL_STEP 17
    #endif
#endif

// Transacoes RPC customizadas entre as metades (RGB por camada e estado/presenca de OLED).
#if defined(RGB_MATRIX_ENABLE) && defined(OLED_ENABLE)
    #define SPLIT_TRANSACTION_IDS_USER SYNC_LAYER_RGB, SYNC_OLED_STATE
#elif defined(RGB_MATRIX_ENABLE)
    #define SPLIT_TRANSACTION_IDS_USER SYNC_LAYER_RGB
#elif defined(OLED_ENABLE)
    #define SPLIT_TRANSACTION_IDS_USER SYNC_OLED_STATE
#endif

// Prototipo de touchpad Azoteq TPS43 (chip IQS572) via I2C no slot OLED (D1=SDA/GP2, D0=SCL/GP3).
// Controlado via flags de build em rules.mk / compile_tergo.sh:
//   TOUCHPAD_SIDE=none|combined|right|left   (padrao nesta branch: combined)
//   TOUCHPAD_ROTATION=0|90|180|270           (padrao: 270)
#ifdef POINTING_DEVICE_ENABLE
    #define SPLIT_POINTING_ENABLE
    #if defined(TERGO_TOUCHPAD_RIGHT)
        #define POINTING_DEVICE_RIGHT
    #elif defined(TERGO_TOUCHPAD_LEFT)
        #define POINTING_DEVICE_LEFT
    #else
        #define POINTING_DEVICE_COMBINED
    #endif
    #define POINTING_DEVICE_TASK_THROTTLE_MS 10

    #define AZOTEQ_IQS5XX_TPS43
    #define AZOTEQ_IQS5XX_REPORT_RATE 10

    // Rotacao configuravel por flag (padrao 270 para montagem vertical 43x40 mm).
    // Atalho de calibracao na bancada: se os eixos ficarem trocados entre si, alternar entre
    // 90 e 270; se alinhados porem invertidos, somar 180 (ex.: 270 <-> 90, 0 <-> 180).
    #ifndef TERGO_TOUCHPAD_ROTATION
        #define TERGO_TOUCHPAD_ROTATION 270
    #endif
    #if TERGO_TOUCHPAD_ROTATION == 90
        #define AZOTEQ_IQS5XX_ROTATION_90
    #elif TERGO_TOUCHPAD_ROTATION == 180
        #define AZOTEQ_IQS5XX_ROTATION_180
    #elif TERGO_TOUCHPAD_ROTATION == 270
        #define AZOTEQ_IQS5XX_ROTATION_270
    #elif TERGO_TOUCHPAD_ROTATION != 0
        #error "TERGO_TOUCHPAD_ROTATION invalido: use 0, 90, 180 ou 270"
    #endif

    // Gestos nativos no chip IQS572 (clique 1 dedo, clique direito 2 dedos, scroll 2 dedos e arrastar).
    #define AZOTEQ_IQS5XX_TAP_ENABLE true
    #define AZOTEQ_IQS5XX_TWO_FINGER_TAP_ENABLE true
    #define AZOTEQ_IQS5XX_SCROLL_ENABLE true
    #define AZOTEQ_IQS5XX_PRESS_AND_HOLD_ENABLE true
    #define AZOTEQ_IQS5XX_SWIPE_X_ENABLE false
    #define AZOTEQ_IQS5XX_SWIPE_Y_ENABLE false
    #define AZOTEQ_IQS5XX_ZOOM_ENABLE false

    // Parametros afinados para boa resposta de tap e drag (referencia Ergohaven Phenom / TPS43).
    #define AZOTEQ_IQS5XX_TAP_TIME 175
    #define AZOTEQ_IQS5XX_TAP_DISTANCE 50
    #define AZOTEQ_IQS5XX_HOLD_TIME 200

    // Auto Mouse Layer: ativa a camada _TOUCH (camada 8) ao mover o trackpad,
    // transformando os polegares da mao oposta em botoes de mouse.
    #define POINTING_DEVICE_AUTO_MOUSE_ENABLE
    #define AUTO_MOUSE_DEFAULT_LAYER 8
    #define AUTO_MOUSE_TIME 700
    #define AUTO_MOUSE_DELAY 200
    #define AUTO_MOUSE_DEBOUNCE 25
    #define TERGO_AUTO_MOUSE_THRESHOLD 10
    #define TERGO_AUTO_MOUSE_ACCUM_TIMEOUT_MS 250
#endif
#endif
