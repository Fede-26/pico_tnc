# Pocket Pico TNC, as a USB dongle for a handheld radio

A packet radio TNC on a Raspberry Pi Pico. This fork of [Pocket Pico](https://github.com/pfiliberti/pico_tnc) adds what a small KISS dongle for a handheld radio and an APRS app needs:

- **KISS that keeps every frame**: an extra separator or a full queue no longer loses one, and received packets reach the app without waiting for the emulated TNC.
- **Volume on the LED** of the board: too low, right or too high.
- **[FX.25](docs/explanation/modem.md#fx25)** forward error correction, in both directions. Older receivers still decode the packets.
- **Waveshare RP2040-Zero** as a second board, with its RGB LED.
- **A circuit with common parts** for a [Baofeng or a Yaesu FT-70D](docs/how-to/connect-a-radio.md), and a layout for a perfboard.

Everything of Pocket Pico is still there, with the full TNC and its mailbox.

## Status

The Pico with this circuit and a Baofeng receives and transmits: packets went from a phone with [Callstone](https://github.com/Fede-26/callstone) to a second radio and back. FX.25 and the RP2040-Zero passed their
tests on a computer, and nobody has tried them on a board yet. The same goes for the FT-70D cable.

## Documentation

The pages in [`docs/`](docs/README.md) are organised with [Diátaxis](https://diataxis.fr/). They cover what this fork adds. The full TNC is in the [manual of Pocket Pico](doc/Pico_TNC_Manual.pdf) and in the [list of its commands](doc/tnc_commands.txt). Start with the tutorial: it needs no radio.

### [Tutorial](docs/README.md#tutorial): learn by doing

- [Your first start, without a radio](docs/tutorials/first-start.md)

### [How-to guides](docs/README.md#how-to-guides): do one thing

- [Build the board](docs/how-to/build-the-board.md)
- [Connect a Baofeng or a Yaesu FT-70D](docs/how-to/connect-a-radio.md)
- [Set the volume and the transmit level](docs/how-to/set-the-levels.md)
- [Connect a phone or a computer](docs/how-to/connect-an-app.md)
- [Solve a problem](docs/how-to/solve-a-problem.md)
- [Change the firmware](docs/how-to/change-the-firmware.md)

### [Reference](docs/README.md#reference): look up a fact

- [Hardware](docs/reference/hardware.md): pins, parts, circuit, cables, LED
- [KISS and settings](docs/reference/kiss.md)

### [Explanation](docs/README.md#explanation): understand how and why

- [The modem](docs/explanation/modem.md)

You need an amateur radio licence to transmit.

## The version for the ESP32-C3

[esp32c3-tnc](https://github.com/Fede-26/esp32c3-tnc) uses the same radio circuit with an ESP32-C3 and a small display.

|                                   | pico_tnc                                       | esp32c3-tnc              |
| --------------------------------- | ---------------------------------------------- | ------------------------ |
| Connection                        | USB, serial wires                              | Bluetooth, Wi-Fi, USB    |
| Display                           | No, an LED shows the volume                    | Yes, with a menu         |
| TNC with commands and a mailbox   | Yes, or KISS                                   | No, KISS only            |
| Transmit level                    | With resistors                                 | In the settings          |
| Packets decoded in the same test  | 741 of 1600                                    | 1002 of 1600             |
| Tried with a radio                | Yes, with a Baofeng                            | Yes, with a Baofeng      |

# The original Pocket Pico

PICO TNC aka (Pocket Pico) is the Terminal Node Controler for Amateur Packet Radio powered by Raspberry Pi Pico. This is a fork of that project. I have removed all of the major features of the code except for the modulator/demodulator section and inserted a z80 emulator from my TNCEMU project that emulates a Heathkit HK21 Pocket Packet. Introductory Video can be seen here: https://youtu.be/zq6JLoosqGQ
![pcb_art](pico-tnc.jpg)

## PICO TNC features

- Encode and decode Bell 202 AFSK signal without modem chip
- Encode and decode of 1600/1800 AFSK for HF Packet (See Branch Pocketpicohf)
- Support USB Serial as well as 3.3v ttl serial interface
- Emulated Support of full tnc and tnc commands including pbbs
- Kiss support at the flip of a switch.
- Operates with open squelch
- TTL Serial Port is configured by emulated TNC parameters when used as a console port.

![pcb_art](pico_tnc_action.jpg)

## How to build
```
git clone https://github.com/Fede-26/pico_tnc.git
cd pico_tnc
mkdir build
cd build
cmake ..
make -j4
(flash 'pico_tnc/pico_tnc.uf2' file to your Pico)
```
## Building with Docker
```
git clone https://github.com/Fede-26/pico_tnc.git
cd pico_tnc
docker build -t pico-builder .
docker run -it --rm -v "$PWD:/vagrant" -w /vagrant pico-builder
mkdir -p build
cd build
cmake ..
make -j4
(flash 'pico_tnc/pico_tnc.uf2' file to your Pico)
```
![bell202-wave](bell202-wave.png)
![terminal-scrren](command.png)
[![schemantic](schematic.jpg)](schematic.png)

The file `pico_tnc.uf2` in this folder is the one of the original project, without the changes of this fork.

## Licence

[BSD 3-Clause](LICENSE), Copyright (c) 2021 Kazuhisa Yokota, JN1DFF. The authors of the emulated TNC and of the emulator are in [CREDITS](CREDITS).
