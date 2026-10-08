#include <stdbool.h>
#include <stdint.h>

#include "common/tusb_common.h"
#include "matrix.h"
#include "keyboard.h"
#include "keymap.h"

#include "class/hid/hid.h"

static uint8_t current_matrix[16];
static uint8_t previous_matrix[16];

void keyboard_init(void) {
    matrix_init();

    for (int col = 0; col < 16; col++) {
        current_matrix[col] = 0;
        previous_matrix[col] = 1;
    }
}

bool keyboard_task(uint8_t keycodes[6], uint8_t *modifier) {

    matrix_scan(current_matrix);

    bool changed = false;

    for (int col = 0; col < 16; col++) {

        if (current_matrix[col] != previous_matrix[col]) changed = true;

        previous_matrix[col] = current_matrix[col];
    }

    if (!changed) return false;

    for (int i = 0; i < 6; i++) keycodes[i] = HID_KEY_NONE;
    *modifier = 0;

    uint8_t keycount = 0;

    for (int col = 0; col < 16; col++) {
        for (int row = 0; row < 8; row++) {

            if (current_matrix[col] & (1u << row)) {

                uint8_t keycode = keymap[col][row];

                if (keycode >= HID_KEY_CONTROL_LEFT && keycode <= HID_KEY_GUI_RIGHT) {

                    *modifier |= TU_BIT(keycode - HID_KEY_CONTROL_LEFT);
                }
                else if (keycount < 6) {

                    keycodes[keycount++] = keycode;
                }
            }

        }
    }

    return true;
    
}