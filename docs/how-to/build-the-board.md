# Build the board

The same circuit fits a Raspberry Pi Pico and a Waveshare RP2040-Zero. The parts and the drawing are in the [hardware reference](../reference/hardware.md).

Build it on a breadboard first and try it with your radio. The levels differ between radios, and a resistor is easier to change there.

## On a breadboard, with a Pico

1. Join all the grounds in one place, next to a GND pin of the Pico. With scattered grounds the pulses of the audio output get into the microphone.
2. Build the receive part, then the PTT, then the transmit audio, as in the [circuit](../reference/hardware.md#circuit).
3. Connect GPIO 16 to GND for KISS.

## Soldered, with an RP2040-Zero

The layout is for a perfboard with separate pads, 17 by 20 holes. All parts lie flat. A program checked it against the circuit, but **nobody has built it yet**.

1. Solder the parts and the RP2040-Zero. Watch the band of the diodes and the flat side of the transistor.

   ![Top side](../images/board-top.svg)

2. Turn the board and make the tracks. This picture is already mirrored.

   ![Bottom side](../images/board-bottom.svg)

3. Leave JP1 open for KISS.

The firmware is the file of the [release](https://github.com/Fede-26/pico_tnc/releases) that ends in `rp2040-zero.uf2`, or a build with `-DPICO_BOARD=waveshare_rp2040_zero`. Nobody has tried it on a board yet: write it
to the bare RP2040-Zero and check USB and the LED before you solder.

## Check before the first start

Without USB and without the radio, use a multimeter:

| Between              | Expect                             |
| -------------------- | ---------------------------------- |
| 3V3 and GND          | Never a short circuit              |
| GPIO 11 and the base | 1 kΩ                               |
| PTT and GND          | No connection                      |

Then connect USB and measure the voltage between GPIO 26 and GND: about 1.65 V. Near 3 V, C1 is missing. Now [connect the radio](connect-a-radio.md).
