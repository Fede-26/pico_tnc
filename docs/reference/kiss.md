# KISS and settings

## KISS

[KISS](http://www.ax25.net/kiss.aspx) over USB, the serial port, or both, with port 0 only.

| Command         | Use                                                                                     |
| --------------- | --------------------------------------------------------------------------------------- |
| 0 Data          | A frame without checksum, up to 1023 bytes                                              |
| 1 TXDELAY       | Skipped: the console sets it                                                            |
| 2 P             | Skipped: the console sets it                                                            |
| 3 SlotTime      | Skipped: the console sets it                                                            |
| 4 TXtail        | Skipped                                                                                 |
| 5 FullDuplex    | Other than 0: transmits without waiting for a free channel, until the restart           |
| 6 SetHardware   | Text `fx25=0`, `fx25=16`, `fx25=32` or `fx25=64`: check bytes in transmission. 0 after each restart. No answer |
| 15 Return       | Skipped: only the mode switch ends KISS                                                 |

The queue holds 16 kB. While it is full, USB makes the program wait, and no frame gets lost.

The emulated TNC goes on working behind KISS: it answers calls to its own callsign, and repeats packets for it while `DIGIPEAT` is on.

## Settings in the console

| Command        | At first | Use                                                              |
| -------------- | -------- | ---------------------------------------------------------------- |
| `MYCALL call`  | `NOCALL` | Callsign of the TNC. It must differ from the one in the app      |
| `DIGIPEAT OFF` | `ON`     | Stops repeating the packets of others                            |
| `TXDELAY n`    | 30       | Time between PTT and data, 10 ms each, up to 120. Saves all settings |

All the others are in the [list of commands](../../doc/tnc_commands.txt).

## Radio

| What       | Value                                                                              |
| ---------- | ---------------------------------------------------------------------------------- |
| Modulation | AFSK Bell 202, 1200 baud, 1200 and 2200 Hz, NRZI                                   |
| Frames     | AX.25 with CRC-16                                                                  |
| FX.25      | [FX.25](https://en.wikipedia.org/wiki/FX.25_Forward_Error_Correction). Reception is always on. A frame that does not fit in a block leaves as plain AX.25 |
