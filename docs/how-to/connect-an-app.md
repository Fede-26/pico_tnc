# Connect a phone or a computer

The TNC must be in KISS mode: on a Pico GPIO 16 is connected to GND, on an RP2040-Zero JP1 is open. It is then a serial port over USB. Any speed is fine except 1200, which starts the boot loader.

## Phone

You need an Android phone with USB host (OTG) and an adapter or a cable for it.

With [Callstone](https://github.com/Fede-26/callstone): **Connections**, **Radio connection**, **USB**, then turn on **Receive**. Turn on **Transmit** only when the
[levels](set-the-levels.md) are right.

[APRSdroid](https://github.com/ge0rg/aprsdroid) has KISS over USB too: protocol **KISS**, link **USB**. Nobody has tried it with this TNC yet.

## Computer

- **Direwolf** and other programs that can open a serial KISS TNC: give them the port, such as `/dev/ttyACM0`.
- **Linux AX.25**: `kissattach /dev/ttyACM0 PORTNAME`.

Only one program at a time can open the port. The callsign with its SSID in the app must differ from the ones in the TNC (`MYCALL`, `MYMCALL`), or the TNC answers in its place.
