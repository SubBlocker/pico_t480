#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>
#include <stdbool.h>

void keyboard_init(void);

bool keyboard_task(uint8_t keycodes[6], uint8_t *modifier);

#endif