# Your first start, without a radio

In this tutorial you put the firmware on a bare Raspberry Pi Pico, give it your callsign and switch it to KISS. You need no radio.

You need:

- a Raspberry Pi Pico and a USB cable that carries data,
- one wire, to connect GPIO 16 to GND,
- a computer with macOS or Linux, and `screen`.

The numbers on this page are GPIO numbers, not the positions of the pins.

## 1. Get the firmware

Download `pico_tnc-VERSION-pico.uf2` from the latest [release](https://github.com/Fede-26/pico_tnc/releases). For a Waveshare RP2040-Zero take the file that ends in `rp2040-zero.uf2`.

Or build it, with [the Pico SDK](https://github.com/raspberrypi/pico-sdk) 2, its ARM compiler and CMake. In the folder of this project:

```sh
export PICO_SDK_PATH=/path/to/pico-sdk
cmake -B build -DPICO_BOARD=pico
cmake --build build -j4
```

The result is `build/pico_tnc/pico_tnc.uf2`. Do not take the file `pico_tnc.uf2` in the main folder: it is the one of the original project, without the changes of this fork.

## 2. Write it

1. Hold **BOOTSEL** on the Pico while you connect USB. A drive called `RPI-RP2` appears.
2. Copy the file to it. The drive disappears, and the Pico starts the TNC.

## 3. Open the console

Leave GPIO 16 free. Find the port and open it:

```sh
ls /dev/cu.usbmodem* /dev/ttyACM* 2>/dev/null
screen PORT 9600
```

Any speed is fine except 1200, which starts the boot loader. On a Pico that never ran this firmware you see:

```text
Please type a star(*) for auto-baud routine.
```

Type `*` and nothing else. The TNC answers with its name and then with `cmd:`.

## 4. Give it a callsign

Type these lines with your callsign instead of `N0CALL`. The TNC needs an SSID that your app does not use, here 2:

```text
MYCALL N0CALL-2
DIGIPEAT OFF
TXDELAY 55
```

`DIGIPEAT` is on at first, and would repeat the packets that ask for your callsign. `TXDELAY` comes last because only a change of it saves everything. Wait for this line:

```text
TNCEMU:Saving Ram Data to Flash
```

Leave `screen` with Ctrl+A, then K, then Y.

## 5. Switch to KISS

Connect GPIO 16 to GND. The Pico restarts within a few seconds. Open the port again: it is silent, because it now waits for an app that speaks KISS.

You have a working TNC. Next, [build the board](../how-to/build-the-board.md) to give it a radio.
