#pragma once

#include <stdbool.h>
#include "esp_err.h"

#include "hid_gamepad.h"

#ifdef __cplusplus
extern "C" {
#endif

// Initialize USB host + HID host for boot keyboards and gamepads
esp_err_t hid_init(void);
void handle_hid_events(void);

// Whether a gamepad is plugged in and its report layout is understood
bool hidhost_gamepad_connected(void);

// What the gamepad last reported: directions, and the buttons behind them.
// Returns false, leaving state untouched, when no gamepad is connected.
bool hidhost_gamepad_get_state(hid_gamepad_state_t *state);

#ifdef __cplusplus
}
#endif
