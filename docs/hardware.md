# Hardware documentation

Brief notes on the hardware implemented or planned so far for the ThinkPad T480 keyboard-controller project.

> **Status:** Work in progress. This document describes the current design at a functional level. Exact component part numbers, pin-to-pin wiring, and the complete power schematic still need to be recorded.

## 1. Power and battery circuit

The portable power section is based on a single-cell lithium-ion battery and a TP4056 charging module, with a P-channel MOSFET (P-MOSFET) used in the power-control circuitry.

### TP4056

The TP4056 is the single-cell Li-ion/LiPo charging controller. It provides the battery-charging function from a suitable 5 V input.

The TP4056 is a **charger, not by itself a complete battery-management system**. Battery overcharge, over-discharge, and over-current protection depend on the protection circuitry present on the particular module or in the surrounding circuit.

### P-channel MOSFET

A P-channel MOSFET is included in the power circuit as a high-side switching element. In this position, it can control whether the battery supply is connected to the downstream load.

The exact gate-control logic and the MOSFET's role in the charging/load-sharing arrangement depend on the final schematic. Do not assume that the MOSFET automatically provides battery protection or ideal power-path management.

### To document

- Battery chemistry, cell count, and rated capacity.
- Exact TP4056 module variant, including whether it has a separate protection IC and protection MOSFETs.
- P-MOSFET part number, pinout, and gate-control circuit.
- Charging input and load-output wiring.
- Whether the keyboard controller can operate while the battery is charging.

## 2. Controller

The keyboard controller is a **Raspberry Pi Pico 2 W**, based on the RP2350 microcontroller.

The Pico handles keyboard-matrix scanning and converts detected key presses into USB HID keyboard reports. Bluetooth HID support is planned but is not yet implemented.

### Current firmware/hardware interface

| Signal | Pico GPIO |
|---|---:|
| SPI chip select (CS) | 17 |
| SPI clock (SCK) | 18 |
| SPI data out (MOSI) | 19 |
| Row sense inputs | 11, 15, 13, 10, 14, 12, 16, 9 |

The SPI interface is used to communicate with the shift-register circuitry that selects the keyboard-matrix columns. The eight row signals are read by the Pico as digital inputs.

The current firmware configuration uses:

- SPI0
- 1 MHz SPI clock
- 16 keyboard columns
- 8 keyboard rows

## 3. Shift registers and keyboard matrix

The original T480 keyboard is a matrix: keys are arranged at intersections of row and column signal lines. A key press electrically connects one row to one column.

The controller does not need a separate GPIO for every key. Instead, it selects columns in sequence and reads the row signals to determine which key intersections are connected.

The shift registers expand the number of controllable outputs available from the Pico. The Pico sends serial data over SPI and uses the shift-register outputs to select the column being scanned.

> The shift-register part number, exact output mapping, latch/enable wiring, and electrical polarity should be added when confirmed from the circuit.

## 4. How matrix scanning works

The current matrix has **16 columns and 8 rows**, giving up to 128 key positions.

A scan cycle works conceptually as follows:

1. The Pico selects one column by sending the appropriate bit pattern to the shift registers.
2. The selected column is driven to its active state.
3. The Pico reads all eight row input pins.
4. Each active row indicates that the key at the intersection of the selected column and that row is pressed.
5. The Pico advances to the next column and repeats the process.
6. After all 16 columns have been checked, the collected states form a complete matrix snapshot.

In simplified pseudocode:

```c
for (int col = 0; col < 16; col++) {
    select_column(col);  // Update shift-register outputs

    for (int row = 0; row < 8; row++) {
        matrix[col][row] = read_row(row);
    }
}
```

The actual active level (high or low), settling delay, and any required blanking between column changes are electrical details that must match the implemented circuit.

### From matrix state to USB keyboard input

The firmware compares the current matrix snapshot with the previous one to detect changes:

- A transition from released to pressed generates a key-down event.
- A transition from pressed to released generates a key-up event.
- The keymap translates each matrix position into the corresponding HID keycode.

The USB HID layer then sends keyboard reports to the host. The current implementation uses TinyUSB.

Debouncing is a separate concern: mechanical contacts can briefly fluctuate when pressed or released. A debounce mechanism should be added or verified before treating every raw matrix transition as a stable key event.

## 5. Current status

| Subsystem | Status |
|---|---|
| Pico 2 W controller | In use |
| Keyboard matrix scanning | Implemented |
| Shift-register column selection | In use |
| USB HID keyboard | Working |
| TP4056 charging circuit | Part of hardware design |
| P-MOSFET power switching | Part of hardware design |
| TrackPoint | Planned |
| Bluetooth HID | Planned |

## 6. Open documentation tasks

- Add a complete power schematic and identify the battery-protection circuitry.
- Record the TP4056 module and P-MOSFET part numbers.
- Record the shift-register part number(s) and full wiring/pin mapping.
- Add a keyboard connector pinout and identify row/column connections.
- Document signal polarity and timing requirements for matrix scanning.
- Add photographs of the assembled circuit and wiring.
