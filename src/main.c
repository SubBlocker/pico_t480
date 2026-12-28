#include "keyboard/keyboard.h"
#include <pico/stdio.h>
#include "pico/cyw43_arch.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "tusb.h"
#include "bsp/board_api.h"

enum {
  ITF_KEYBOARD = 0,
  ITF_MOUSE = 1
};


int main() {

    board_init();
    keyboard_init();

    // init device stack on configured roothub port
    tusb_rhport_init_t dev_init = {
        .role = TUSB_ROLE_DEVICE,
        .speed = TUSB_SPEED_AUTO
    };

    tusb_init(BOARD_TUD_RHPORT, &dev_init);

    board_init_after_tusb();

    // Initialise the Wi-Fi chip
    if (cyw43_arch_init()) {
        printf("Wi-Fi init failed\n");
        return -1;
    }

    // Example to turn on the Pico W LED
    cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);

    while(true) {

        tud_task(); // tinyusb device task

        if (tud_hid_n_ready(ITF_KEYBOARD)) {

            uint8_t keycodes[6];
            uint8_t modifier;

            if (keyboard_task(keycodes, &modifier)) {
                
                tud_hid_n_keyboard_report(ITF_KEYBOARD, 0, modifier, keycodes);
            }
        }
    }

}

// Invoked when received GET_REPORT control request
// Application must fill buffer report's content and return its length.
// Return zero will cause the stack to STALL request
uint16_t tud_hid_get_report_cb(uint8_t itf, uint8_t report_id, hid_report_type_t report_type, uint8_t* buffer, uint16_t reqlen)
{
  // TODO not Implemented
  (void) itf;
  (void) report_id;
  (void) report_type;
  (void) buffer;
  (void) reqlen;

  return 0;
}

// Invoked when received SET_REPORT control request or
// received data on OUT endpoint ( Report ID = 0, Type = 0 )
void tud_hid_set_report_cb(uint8_t itf, uint8_t report_id, hid_report_type_t report_type, uint8_t const* buffer, uint16_t bufsize)
{
  // TODO set LED based on CAPLOCK, NUMLOCK etc...
  (void) itf;
  (void) report_id;
  (void) report_type;
  (void) buffer;
  (void) bufsize;
}