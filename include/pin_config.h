#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

// Keyboard matrix shift registers
#define PIN_MATRIX_CS      17
#define PIN_MATRIX_SCK     18
#define PIN_MATRIX_MOSI    19
#define SPI_PORT           spi0
#define SPI_FREQUENCY      1000000

// Keyboard matrix sense inputs

static const uint8_t matrix_sense_pins[8] = {
    11, 15, 13, 10, 14, 12, 16, 9
};

// Keyboard Fn key input
#define PIN_KEYBOARD_FN    0

// Keyboard LEDs
#define PIN_LED_CAPS       0
#define PIN_LED_FNLOCK     0
#define PIN_LED_MUTE       0
#define PIN_LED_MICMUTE    0

// TrackPoint PS/2
#define PIN_TP_DATA        2
#define PIN_TP_CLOCK       3
#define PIN_TP_RST         7

// TrackPoint buttons
#define PIN_TP_LEFT        4
#define PIN_TP_MIDDLE      5
#define PIN_TP_RIGHT       6

#endif