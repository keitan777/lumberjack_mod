
/* Copyright 2020 Paul James
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License
 * as published by the Free Software Foundation, either version 2
 * of the License, or (at your option) any later version.
 */

#include "lumberjack_led_vial.h"

/*
 * LED polarity: Active HIGH (Lumberjack Rev1.9)
 * LED cathodes are connected to GND.
 * HIGH = ON
 * LOW  = OFF
 */
#define LED_ON(pin)  gpio_write_pin_high(pin)
#define LED_OFF(pin) gpio_write_pin_low(pin)

static uint8_t pressed_keys = 0;

/* Initialize LEDs */
void keyboard_pre_init_kb(void) {
    gpio_set_pin_output(LED1);
    gpio_set_pin_output(LED2);

    /* LED1: normally ON */
    LED_ON(LED1);

    /* LED2: base layer OFF */
    LED_OFF(LED2);

    keyboard_pre_init_user();
}

/* LED1: OFF while any key is pressed */
bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        if (pressed_keys < UINT8_MAX) {
            pressed_keys++;
        }
    } else {
        if (pressed_keys > 0) {
            pressed_keys--;
        }
    }

    if (pressed_keys > 0) {
        LED_OFF(LED1);
    } else {
        LED_ON(LED1);
    }

    return process_record_user(keycode, record);
}

/* LED2: ON while any non-base layer is active */
layer_state_t layer_state_set_kb(layer_state_t state) {
    state = layer_state_set_user(state);

    if (get_highest_layer(state) > 0) {
        LED_ON(LED2);
    } else {
        LED_OFF(LED2);
    }

    return state;
}