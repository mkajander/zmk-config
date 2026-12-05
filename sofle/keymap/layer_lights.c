// SPDX-License-Identifier: GPL-2.0-or-later
//
// Per-layer lighting for the Keebart Sofle Choc Pro.
//
// - Base layer: all keys static white.
// - Game layer: the RGB effect that is set in Vial (no change).
// - Other layers: one color per layer. Only the keys that have a keycode on
//   that layer are lit; transparent keys are dark.
//
// Layer numbers match current-sofle.vil. If you move a layer in Vial, change
// the numbers below.
//
// Only the half that is connected to the computer has the keymap that Vial
// writes. That half calculates which LEDs to light and sends the result to
// the other half.

#include <string.h>
#include QMK_KEYBOARD_H
#include "keymap_introspection.h"
#include "transactions.h"

#define L_BASE 0
#define L_SYMBOLS 1
#define L_FUNCTION 2
#define L_NUMBERS 3
#define L_GAME_SHIFT 4
#define L_GAME_NUMPAD 5
#define L_GAME 9

// How often the master sends the state again, even if it did not change.
// This repairs the other half after it restarts, and picks up keymap changes
// that you make in Vial.
#define RESEND_INTERVAL_MS 500

_Static_assert(RGB_MATRIX_LED_COUNT <= 64, "the LED mask is 64 bits");
_Static_assert(RGB_MATRIX_MAXIMUM_BRIGHTNESS == 50, "config.h must set the brightness limit");

typedef struct __attribute__((packed)) {
    uint8_t  layer;
    uint64_t mask;
} lights_state_t;

// Until the first update arrives, light all keys white.
static lights_state_t lights = {L_BASE, UINT64_MAX};

// The layer that the lighting shows. A layer that is on above Base wins over
// Game, so that you see L4, L5, L2 or L3 while you hold them in game mode.
static uint8_t shown_layer(layer_state_t state) {
    uint8_t top = get_highest_layer(state & ~((layer_state_t)1 << L_GAME));
    if (top > L_BASE) {
        return top;
    }
    return layer_state_cmp(state, L_GAME) ? L_GAME : L_BASE;
}

// The LEDs of the keys that have a keycode on the layer.
static uint64_t layer_mask(uint8_t layer) {
    uint64_t mask = 0;
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led == NO_LED) {
                continue;
            }
            if (layer == L_BASE || keycode_at_keymap_location(layer, row, col) != KC_TRNS) {
                mask |= (uint64_t)1 << led;
            }
        }
    }
    return mask;
}

static hsv_t layer_color(uint8_t layer) {
    switch (layer) {
        case L_SYMBOLS:
            return (hsv_t){HSV_PURPLE};
        case L_FUNCTION:
            return (hsv_t){HSV_GREEN};
        case L_NUMBERS:
            return (hsv_t){HSV_BLUE};
        case L_GAME_SHIFT:
            return (hsv_t){HSV_YELLOW};
        case L_GAME_NUMPAD:
            return (hsv_t){HSV_CYAN};
        default:
            return (hsv_t){HSV_WHITE};
    }
}

static void lights_sync_slave(uint8_t in_len, const void *in_data, uint8_t out_len, void *out_data) {
    if (in_len == sizeof(lights_state_t)) {
        memcpy(&lights, in_data, sizeof(lights_state_t));
    }
}

void keyboard_post_init_user(void) {
    transaction_register_rpc(RPC_ID_USER_LAYER_LIGHTS, lights_sync_slave);
}

void housekeeping_task_user(void) {
    if (!is_keyboard_master()) {
        return;
    }
    static uint32_t last_send = 0;

    uint8_t layer = shown_layer(layer_state);
    bool    changed = layer != lights.layer;
    if (changed || timer_elapsed32(last_send) > RESEND_INTERVAL_MS) {
        lights.layer = layer;
        lights.mask  = layer_mask(layer);
        // If the other half is not connected, the send fails. Try again at
        // the next interval, not in every loop, so that key scans stay fast.
        transaction_rpc_send(RPC_ID_USER_LAYER_LIGHTS, sizeof(lights), &lights);
        last_send = timer_read32();
    }
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    if (lights.layer == L_GAME) {
        return false;
    }
    hsv_t hsv = layer_color(lights.layer);
    hsv.v     = rgb_matrix_get_val();
    rgb_t rgb = hsv_to_rgb(hsv);

    for (uint8_t i = led_min; i < led_max; i++) {
        if (lights.mask & ((uint64_t)1 << i)) {
            rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
        } else {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
    }
    return false;
}
