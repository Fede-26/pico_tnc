# Change the firmware

## Run the tests

KISS, the receiver, FX.25 and the LED also run on a computer, without a board:

```sh
tests/run.sh
```

It needs a C compiler and takes a few seconds.

## Build and write

```sh
export PICO_SDK_PATH=/path/to/pico-sdk
cmake -B build -DPICO_BOARD=pico
cmake --build build -j4
```

For the RP2040-Zero use `-DPICO_BOARD=waveshare_rp2040_zero` and another folder. The [README](../../README.md#how-to-build) shows how to build with Docker instead.

Hold **BOOTSEL** while you connect USB, and copy `build/pico_tnc/pico_tnc.uf2` to the drive that appears. The settings stay.

## Where things are

| File in `pico_tnc/`            | Content                                       |
| ------------------------------ | --------------------------------------------- |
| `receive.c`, `decode.c`        | Sound from the converter, bits, frames        |
| `bell202.c`, `filter.c`        | Tones                                         |
| `fx25.c`, `fx25_frame.c`       | FX.25                                         |
| `send.c`                       | Channel access, PTT, transmitted sound        |
| `kiss.c`, `tty.c`, `serial.c`  | KISS, USB and the serial port                 |
| `level.c`, `rgb_led.c`         | Volume on the LED                             |
| `tnc.c`, `../z80emu/`          | The emulated TNC with its commands            |

Pins are in `tnc.h`, `send.c` and `receive.c`.
