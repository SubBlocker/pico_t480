#ifndef MATRIX_H
#define MATRIX_H

#include <stdint.h>

void matrix_init(void);

/*
    The state of the 16x8 keyboard matrix is saved as a 16-column array of 8-bit unsigned integers.
*/
void matrix_scan(uint8_t matrix[16]);

#endif