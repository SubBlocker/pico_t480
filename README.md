# ThinkPad T480 Keyboard Controller

An RP2350-based replacement controller for the Lenovo ThinkPad T480 internal keyboard, aiming to bring the original keyboard, TrackPoint and Bluetooth connectivity to a standalone USB/Bluetooth HID device.

The project uses a **Raspberry Pi Pico 2 W** to interface directly with the T480 keyboard matrix and expose it as a standard USB HID keyboard. The long-term goal is to preserve the original ThinkPad typing experience while making the keyboard usable independently of the laptop.

> **Project status: Work in progress**
>
> - [x] Keyboard matrix interfacing
> - [x] USB HID keyboard functionality
> - [ ] TrackPoint support
> - [ ] Bluetooth HID support

![A working prototype](photos/keyboard_image.jpg)

## Features

### Implemented
- Direct interfacing with the original ThinkPad T480 keyboard matrix.
- USB HID keyboard emulation.
- Native firmware written in C using the Raspberry Pi Pico SDK.
- TinyUSB-based USB device implementation.

### Planned
- TrackPoint support, including mouse movement and button inputs.
- Bluetooth HID support using the Pico 2 W's wireless capabilities.
- Integration of keyboard, TrackPoint and auxiliary controls into a unified controller.

## Hardware

| Component | Description |
|---|---|
| Microcontroller | Raspberry Pi Pico 2 W (RP2350) |
| Keyboard | Lenovo ThinkPad T480, FRU 01HX389 |
| Two 8-bit shift registers | 74HC595 |
| P-MOSFET | Wayon WML50P04TS |
| Battery | 1S 3,7V Li-Pol |
| Battery charging | TP4056 + protection circuit |
| Ribbon connector | 36-pin, 0.5 mm pitch (keyboard) |
| Ribbon connector | 12-pin, 1.0 mm pitch (trackpoint) |

### Keyboard interface

The original keyboard is connected through a 36-pin FFC ribbon cable. Its key matrix is scanned directly by the Pico.

Current matrix configuration:
- 8 rows (inputs scanned via Pico GPIO)
- 16 columns (driven by shift registers over SPI)
- No external diodes
- SPI0-based scanning
- 1 MHz SPI clock

### GPIO assignments

| Function | GPIO |
|---|---|
| Row 0–7 | 11, 15, 13, 10, 14, 12, 16, 9 |
| SPI CS | 17 |
| SPI SCK | 18 |
| SPI MOSI | 19 |
| LED outputs | 7, 8, 20, 21 |

## Software

The firmware is written in C and built using the Raspberry Pi Pico SDK.

| Dependency | Version |
|---|---|
| Raspberry Pi Pico SDK | 2.3.1 |
| ARM toolchain | 15_2_Rel1 |
| picotool | 2.3.1 |
| USB stack | TinyUSB |

### USB identification

The firmware currently uses the following USB identifiers:

| Identifier | Value |
|---|---|
| VID | `0xCafe` |
| PID | `0x4013` |

The USB device exposes keyboard HID functionality, with additional interfaces intended for future peripherals and debugging.

## Building

Clone the repository:

```bash
git clone https://github.com/USERNAME/pico_t480.git
cd pico_t480
```

Configure the Raspberry Pi Pico SDK environment and build the project:

```bash
mkdir build
cd build

cmake ..
make -j$(nproc)
```

Flash the resulting `.uf2` firmware using BOOTSEL mode or `picotool`.

> Build instructions are preliminary and may need adjustment depending on the local Pico SDK installation and CMake configuration.

## Roadmap

The project is being developed incrementally, prioritizing a working keyboard before adding additional functionality.

- [x] Reverse-engineer the keyboard matrix.
- [x] Implement matrix scanning.
- [x] Implement USB HID keyboard reports.
- [ ] Improve key handling and firmware reliability.
- [ ] Interface with the TrackPoint.
- [ ] Implement TrackPoint mouse HID reports.
- [ ] Implement Bluetooth HID.
- [ ] Support simultaneous keyboard and TrackPoint operation over USB and Bluetooth.
- [ ] Document hardware assembly and wiring.

## Motivation

ThinkPads are well known for their keyboards and TrackPoints. However, the internal keyboard is normally tied to the laptop's motherboard.

This project explores the possibility of turning the original T480 keyboard into an independent input device, retaining its familiar hardware while replacing the original controller with an open, programmable solution.

## License

TBD.
