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

#include QMK_KEYBOARD_H

#include "oled.h"
#include "art/moon_tergo.h"
#include "layers.h"
#include "split_util.h"
#include "transactions.h"
#include <string.h>

#define TERGO_ENABLE_ANIMATION

#ifdef OLED_ENABLE

const uint16_t TIME_BETWEEN_FRAMES_ANIMATION = OLED_UPDATE_INTERVAL; // Deve ser 50ms para teclados split por default
const uint16_t TIME_BETWEEN_LOOPING_ANIMATION = 7000;

uint8_t frame_count = 1;
uint8_t current_logo_frame = 0;
uint16_t time_between_frames = 0;
uint16_t key_timer;
bool timer_initialized = false;
bool refresh_logo_right_away = false;
uint8_t last_logo_layer = 0xFF;
bool last_logo_number_mode = false;
bool last_logo_show_layer = false;

extern bool is_oled_enabled;
extern bool print_layer_number_instead_of_text;
extern bool oled_prefer_logo;

#define OLED_SYNC_INTERVAL_MS 250

typedef struct {
    uint8_t oled_enabled;
    uint8_t master_has_oled;
    uint8_t print_layer_number;
    uint8_t caps_word_on;
    uint8_t prefer_logo;
} oled_sync_m2s_t;

typedef struct {
    uint8_t slave_has_oled;
} oled_sync_s2m_t;

typedef enum {
    OLED_SCREEN_NONE = 0,
    OLED_SCREEN_STATUS,
    OLED_SCREEN_ADJUST,
    OLED_SCREEN_LOGO,
} oled_screen_t;

static bool          local_has_oled       = false;
static bool          peer_has_oled        = false;
static bool          synced_oled_enabled  = true;
static bool          synced_caps_word_on  = false;
static bool          oled_sync_dirty      = true;
static oled_screen_t last_screen          = OLED_SCREEN_NONE;

static void oled_sync_slave_handler(uint8_t in_buflen, const void *in_data, uint8_t out_buflen, void *out_data) {
    if (in_buflen >= sizeof(oled_sync_m2s_t) && in_data != NULL) {
        const oled_sync_m2s_t *m2s = (const oled_sync_m2s_t *)in_data;
        synced_oled_enabled                = m2s->oled_enabled != 0;
        peer_has_oled                      = m2s->master_has_oled != 0;
        print_layer_number_instead_of_text = m2s->print_layer_number != 0;
        synced_caps_word_on                = m2s->caps_word_on != 0;
        oled_prefer_logo                   = m2s->prefer_logo != 0;
    }

    if (out_buflen >= sizeof(oled_sync_s2m_t) && out_data != NULL) {
        oled_sync_s2m_t *s2m = (oled_sync_s2m_t *)out_data;
        s2m->slave_has_oled  = local_has_oled ? 1 : 0;
    }
}

void oled_post_init_user(void) {
    // Em keyboard_init(), oled_init() ja executou antes de keyboard_post_init_user().
    // Se nao houver OLED fisico no endereco I2C 0x3C desta metade, is_oled_on() e false.
    local_has_oled = is_oled_on();
    transaction_register_rpc(SYNC_OLED_STATE, oled_sync_slave_handler);
}

void oled_sync_force(void) {
    oled_sync_dirty = true;
}

void oled_sync_task(void) {
    if (!is_keyboard_master()) {
        return;
    }

    if (!is_transport_connected()) {
        peer_has_oled   = false;
        oled_sync_dirty = true;
        return;
    }

    static oled_sync_m2s_t last_sent = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    static uint32_t        last_sync = 0;

    oled_sync_m2s_t m2s = {
        .oled_enabled       = is_oled_enabled ? 1 : 0,
        .master_has_oled    = local_has_oled ? 1 : 0,
        .print_layer_number = print_layer_number_instead_of_text ? 1 : 0,
#ifdef CAPS_WORD_ENABLE
        .caps_word_on       = is_caps_word_on() ? 1 : 0,
#else
        .caps_word_on       = 0,
#endif
        .prefer_logo        = oled_prefer_logo ? 1 : 0,
    };

    bool changed = (memcmp(&m2s, &last_sent, sizeof(m2s)) != 0);
    if (!changed && !oled_sync_dirty && timer_elapsed32(last_sync) < OLED_SYNC_INTERVAL_MS) {
        return;
    }

    oled_sync_s2m_t s2m = {0};
    if (transaction_rpc_exec(SYNC_OLED_STATE, sizeof(m2s), &m2s, sizeof(s2m), &s2m)) {
        peer_has_oled   = s2m.slave_has_oled != 0;
        last_sent       = m2s;
        oled_sync_dirty = false;
    } else {
        peer_has_oled = false;
    }
    last_sync = timer_read32();
}

void suspend_power_down_user(void) {
    oled_off();
}

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    (void)rotation;
    return OLED_ROTATION_270;
}

static char buffer[9];

static bool is_base_layer(uint8_t layer) {
    return (layer == _BASIC || layer == _ADEPT || layer == _CUSTOM);
}

static void print_layer_number(uint8_t layer, bool with_newline) {
    snprintf(buffer, sizeof(buffer), with_newline ? "Lyr%2d\n" : "Lyr%2d", layer);
    oled_write(buffer, false);
}

static void write_layer_label(uint8_t layer, bool with_newline) {
    if (print_layer_number_instead_of_text) {
        print_layer_number(layer, with_newline);
        return;
    }

    const char *label = NULL;
    switch (layer) {
        case _BASIC:
        case _ADEPT:
        case _CUSTOM:
            label = PSTR("Base ");
            break;
        case _SYMB_AND_NAV:
            label = PSTR("SymNv");
            break;
        case _ADJUST:
            label = PSTR("Confg");
            break;
        case _MEDIA:
            label = PSTR("Media");
            break;
        case _NUMPAD:
            label = PSTR("NumPd");
            break;
        case _MOUSE:
            label = PSTR("Mouse");
            break;
        case _TOUCH:
            label = PSTR("Touch");
            break;
        default:
            print_layer_number(layer, with_newline);
            return;
    }

    if (with_newline) {
        oled_write_ln_P(label, false);
    } else {
        oled_write_P(label, false);
    }
}

static void render_logo_layer_footer(uint8_t frame_idx, bool show_layer_overlay) {
    uint8_t active_layer = get_highest_layer(layer_state);
    bool    show_custom  = show_layer_overlay && !is_base_layer(active_layer);

    if (!show_custom) {
        // Restaura os pixels originais da palavra "Tergo" no frame atual:
        // barra superior do 'T' na linha 14 (Y = 119, colunas 2..6) e toda a linha 15 (bytes 480..511).
        for (uint16_t i = 450; i <= 454; i++) {
            oled_write_raw_byte(pgm_read_byte(&moon_tergo[frame_idx][i]), i);
        }
        for (uint16_t i = 480; i < 512; i++) {
            oled_write_raw_byte(pgm_read_byte(&moon_tergo[frame_idx][i]), i);
        }
        return;
    }

    // Apaga apenas a barra superior do 'T' (Y = 119, colunas 2..6), preservando estrelas e meteoro.
    for (uint8_t x = 2; x <= 6; x++) {
        oled_write_pixel(x, 119, false);
    }

    // Limpa a linha 15 (bytes 480..511) e escreve o nome ou numero da camada ativa.
    for (uint16_t i = 480; i < 512; i++) {
        oled_write_raw_byte(0x00, i);
    }
    oled_set_cursor(0, 15);
    write_layer_label(active_layer, false);
}

void render_logo(bool show_layer_overlay) {
    bool frame_drawn = false;

    #ifndef TERGO_ENABLE_ANIMATION

    if (refresh_logo_right_away) {
        refresh_logo_right_away = false;
        oled_set_cursor(0, 0);
        oled_write_raw_P(moon_tergo[0], sizeof(moon_tergo[0]));
        current_logo_frame = 0;
        frame_drawn        = true;
    }

    #else

    if (!timer_initialized) {
        key_timer         = timer_read();
        timer_initialized = true;
    }

    if (frame_count == 0) {
        time_between_frames = TIME_BETWEEN_LOOPING_ANIMATION;
    } else {
        time_between_frames = TIME_BETWEEN_FRAMES_ANIMATION;
    }

    if ((timer_elapsed(key_timer) > time_between_frames) || (refresh_logo_right_away == true)) {
        refresh_logo_right_away = false;
        oled_set_cursor(0, 0);
        oled_write_raw_P(moon_tergo[frame_count], sizeof(moon_tergo[frame_count]));

        current_logo_frame = frame_count;
        frame_count        = (frame_count + 1) % TERGO_ANIMATION_NUM_OF_FRAMES;
        key_timer          = timer_read();
        frame_drawn        = true;
    }

    #endif

    uint8_t active_layer    = get_highest_layer(layer_state);
    bool    overlay_changed = (active_layer != last_logo_layer) ||
                              (print_layer_number_instead_of_text != last_logo_number_mode) ||
                              (show_layer_overlay != last_logo_show_layer);

    if (frame_drawn || overlay_changed) {
        render_logo_layer_footer(current_logo_frame, show_layer_overlay);
        last_logo_layer       = active_layer;
        last_logo_number_mode = print_layer_number_instead_of_text;
        last_logo_show_layer  = show_layer_overlay;
    }
}

#define PERCENTAGE_STR_SIZE 5

char percentage_str[PERCENTAGE_STR_SIZE];

void print_percentage_str(uint8_t value, uint8_t max_value) {
    uint8_t percentage = (value * 100) / max_value;

    snprintf(percentage_str, PERCENTAGE_STR_SIZE, "%3d%%", percentage);
    oled_write(percentage_str, false);
    //oled_write_P(PSTR("%"), false);
}

// Showed if you have RGB and when in _ADJUST layer
void render_adjust(uint8_t col, uint8_t line) {
    oled_set_cursor(col, line);

    oled_write_ln_P(PSTR("v1.09"), false);

    line += 2;
    oled_set_cursor(col, line);

    oled_write_P(PSTR(" RGB "), false);
    line += 2;
    oled_set_cursor(col, line);

    #ifndef RGB_MATRIX_ENABLE

    oled_write_P(PSTR(" No  "), false);

    #else

    bool    enabled = rgb_matrix_is_enabled();
    uint8_t mode    = rgb_matrix_get_mode();
    HSV     hsv     = rgb_matrix_get_hsv();
    uint8_t speed   = rgb_matrix_get_speed();

    if (!enabled) {
        oled_write_P(PSTR(" OFF "), false);
    }
    else {
        oled_write_P(PSTR(" ON  "), false);
    }

    line += 2;
    oled_set_cursor(col, line);

    oled_write_P(PSTR("B"), false);
    print_percentage_str(hsv.v, RGB_MATRIX_MAXIMUM_BRIGHTNESS);
    line += 2;
    oled_set_cursor(col, line);

    oled_write_P(PSTR("M"), false);
    oled_advance_char();
    oled_write(get_u8_str(mode, ' '), false);
    line += 2;
    oled_set_cursor(col, line);

    oled_write_P(PSTR("S"), false);
    print_percentage_str(hsv.s, 255);
    line += 2;
    oled_set_cursor(col, line);

    oled_write_P(PSTR("H"), false);
    oled_advance_char();
    oled_write(get_u8_str(hsv.h, ' '), false);
    line += 2;
    oled_set_cursor(col, line);

    oled_write_P(PSTR("P"), false);
    print_percentage_str(speed, 255);
    #endif
}


static void print_status_narrow(void) {
    // Print current mode
    oled_write_ln_P(PSTR("Tergo"), false);
    oled_write_ln_P(PSTR(""), false);

    oled_write_ln_P(PSTR("MODE "), false);

    if (print_layer_number_instead_of_text == true) {
        print_layer_number(get_highest_layer(default_layer_state), true);
    } else {
        switch (get_highest_layer(default_layer_state)) {
            case _BASIC:
                oled_write_ln_P(PSTR("Basic"), false);
                break;
            case _ADEPT:
                oled_write_ln_P(PSTR("Adept"), false);
                break;
            default:
                oled_write_ln_P(PSTR("Other"), false);
                break;
        }
    }
    oled_write_P(PSTR("\n"), false);

    // Print current layer
    oled_write_ln_P(PSTR("LAYER"), false);
    write_layer_label(get_highest_layer(layer_state), true);

    oled_write_ln_P(PSTR(""), false);
    led_t led_usb_state = host_keyboard_led_state();

    switch (get_highest_layer(layer_state)) {
        case _NUMPAD:
            oled_write_P(PSTR("NumLk"), led_usb_state.num_lock);
            break;
        case _MOUSE:
            oled_write_P(PSTR("ScrLk"), led_usb_state.scroll_lock);
            break;
        default: {
#ifdef CAPS_WORD_ENABLE
            bool caps_word_active = is_keyboard_master() ? is_caps_word_on() : synced_caps_word_on;
#else
            bool caps_word_active = false;
#endif
            oled_write_P(PSTR("CpsLk"), led_usb_state.caps_lock || caps_word_active);
            break;
        }
    }
}

bool oled_task_user(void) {
    bool should_be_on = is_keyboard_master() ? is_oled_enabled : synced_oled_enabled;
    if (!should_be_on) {
        oled_off();
        last_screen = OLED_SCREEN_NONE;
        return false;
    }

    oled_on();
    if (!is_oled_on()) {
        return false;
    }

    bool has_dual_oled = local_has_oled && peer_has_oled;
    bool in_adjust     = (get_highest_layer(layer_state) == _ADJUST);

    oled_screen_t screen;
    if (has_dual_oled) {
        // Com dois OLEDs: master mostra status (ou animacao Tergo se preferida);
        // slave mostra Adjust na camada Config e logo nas demais.
        if (is_keyboard_master()) {
            screen = oled_prefer_logo ? OLED_SCREEN_LOGO : OLED_SCREEN_STATUS;
        } else {
            screen = in_adjust ? OLED_SCREEN_ADJUST : OLED_SCREEN_LOGO;
        }
    } else {
        // Com apenas um OLED (em qualquer metade): mostra Adjust na camada Config
        // e alterna entre status e a animacao da Tergo nas demais camadas.
        if (in_adjust) {
            screen = OLED_SCREEN_ADJUST;
        } else {
            screen = oled_prefer_logo ? OLED_SCREEN_LOGO : OLED_SCREEN_STATUS;
        }
    }

    if (screen != last_screen) {
        oled_clear();
        if (screen == OLED_SCREEN_LOGO) {
            refresh_logo_right_away = true;
            last_logo_layer         = 0xFF;
        }
        last_screen = screen;
    }

    switch (screen) {
        case OLED_SCREEN_STATUS:
            print_status_narrow();
            break;
        case OLED_SCREEN_ADJUST:
            render_adjust(0, 0);
            break;
        case OLED_SCREEN_LOGO: {
            bool show_layer_overlay = oled_prefer_logo && (!has_dual_oled || is_keyboard_master());
            render_logo(show_layer_overlay);
            break;
        }
        default:
            break;
    }

    return false;
}

#endif
