#include "hardware/gpio.h"
#include "hardware/spi.h"
#include "hardware/timer.h"

#include "pin_config.h"
#include "matrix.h"

/*
    Matrix initialization
*/
void matrix_init(void) {

    spi_init(SPI_PORT, SPI_FREQUENCY);

    gpio_set_function(PIN_MATRIX_CS,   GPIO_FUNC_SIO);
    gpio_set_function(PIN_MATRIX_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(PIN_MATRIX_MOSI, GPIO_FUNC_SPI);

    gpio_set_dir(PIN_MATRIX_CS, GPIO_OUT);
    gpio_put(PIN_MATRIX_CS, 0);

    for (int row = 0; row < 8; row++) {

        gpio_init(matrix_sense_pins[row]);
        gpio_set_dir(matrix_sense_pins[row], GPIO_IN);
        gpio_pull_up(matrix_sense_pins[row]);
    }

}

/*
    Matrix logic
*/
void matrix_scan(uint8_t matrix[16]) {

    uint8_t register_data[2];

    for (int col = 0; col < 16; col++) {

        /*
            This creates a 16-bit pattern (1111 1110 -> 1111 1101 -> etc.),
            then splits it between two 8-bit blocks to be shifted out by spi,
            resulting in all the columns being HIGH except one (specified by col).
        */

        uint16_t pattern = ~(1u << col);

        register_data[0] = pattern >> 8;
        register_data[1] = pattern & 0xff;

        gpio_put(PIN_MATRIX_CS, 0);
        spi_write_blocking(SPI_PORT, register_data, 2);
        gpio_put(PIN_MATRIX_CS, 1);
        busy_wait_us(1);                        // Wait for the shift registers to finish shifting

        /*
            For a specific LOW triggered on a column by the shift registers,
            this saves the values of all the rows. We use *gpio_get_all()* to
            read the state of all the gpio pins at once, reducing the number
            of times we have to access the Pico's data register.
        */

        matrix[col] = 0;

        uint32_t gpio_state = gpio_get_all();

        for (int row = 0; row < 8; row++) {

            if (!(gpio_state & (1u << matrix_sense_pins[row]))) {
                matrix[col] |= 1u << row;
            }
        }

    }

}