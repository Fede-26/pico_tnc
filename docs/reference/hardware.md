# Hardware

All numbers are GPIO numbers.

## Boards

| Board                  | `PICO_BOARD`            | Tried                                |
| ---------------------- | ----------------------- | ------------------------------------ |
| Raspberry Pi Pico      | `pico`                  | Yes, with a Baofeng, both directions |
| Waveshare RP2040-Zero  | `waveshare_rp2040_zero` | Built and tested on a computer only  |

## Pins

| Use                                 | Pico                       | RP2040-Zero                |
| ----------------------------------- | -------------------------- | -------------------------- |
| Sound from the radio                | 26                         | 26                         |
| Sound to the radio, as pulses       | 10                         | 10                         |
| PTT, high to transmit               | 11                         | 11                         |
| Mode of USB                         | 16: GND is KISS            | 8: GND is the console      |
| Second and third mode switch        | 17, 18                     | 17, 18                     |
| Volume                              | LED on the board (25)      | RGB LED (16)               |
| Carrier, for an LED                 | 12                         | 12, and blue on the RGB LED |
| Console and station LED             | 14, 15                     | 14, 15                     |
| Serial port, 3.3 V: out, in         | 0, 1                       | 0, 1                       |

Without the switches 17 and 18 the serial port is always the opposite of USB: the console while USB is KISS, and KISS at 115200 baud while USB is the console. The
[manual](../../doc/Pico_TNC_Manual.pdf) lists the other combinations.

## Circuit

![Circuit](../images/schematic.svg)

| Part       | Value                 | Purpose                                                               |
| ---------- | --------------------- | --------------------------------------------------------------------- |
| R1         | 1 kΩ                  | Limits the current into the diodes                                    |
| C1         | 100 nF (104)          | Keeps the direct voltage of the radio out                             |
| R2, R3     | 10 kΩ                 | Put the silent input in the middle, at 1.65 V                         |
| D1, D2     | 1N4007                | Keep the input between ground and 3.3 V if the volume is too high     |
| R4, C2     | 220 Ω, 100 nF (104)   | Turn the pulses into sound: they cut above 7 kHz                      |
| R5, R6, R7 | 10 kΩ, 10 kΩ, 220 Ω   | Divide the level by about 24 for the microphone input                 |
| C3         | 100 nF (104)          | Keeps the microphone supply of the radio out                          |
| R8         | 1 kΩ                  | Limits the current into the base                                      |
| R9         | 10 kΩ                 | Keeps the PTT off while the chip starts                               |
| Q1         | PN2222                | Connects PTT to ground. Its pins are emitter, base, collector, seen from the flat side |

The [printed circuit board](../../pico-pcb) of Pocket Pico has a different circuit.

## Cables

| Signal | Baofeng, Kenwood plugs | Yaesu FT-70D, 3.5 mm with 4 contacts |
| ------ | ---------------------- | ------------------------------------ |
| SPK    | 2.5 mm plug, tip       | Tip                                  |
| GND    | 2.5 mm plug, sleeve    | Sleeve                               |
| MIC    | 3.5 mm plug, ring      | Contact 3 from the tip, second ring  |
| PTT    | 3.5 mm plug, sleeve    | Contact 3 too, through 2 kΩ          |

The Baofeng cable was tried. The FT-70D cable follows published circuits and was not tried yet. The [guide](../how-to/connect-a-radio.md) has the sources and the settings of the radios.

## LED

The right volume is from 0.2 to 0.6 V effective value at GPIO 26.

| State                  | Pico                              | RP2040-Zero |
| ---------------------- | --------------------------------- | ----------- |
| No audio               | Off                               | Off         |
| Volume too low         | Blinks once a second              | Yellow      |
| Volume right           | On                                | Green       |
| Volume too high        | Blinks ten times a second         | Purple      |
| Receives a packet      | Shows the volume                  | Blue        |
| Transmits              | Keeps the last volume             | Red         |
