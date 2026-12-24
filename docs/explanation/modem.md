# The modem

A packet of APRS has 1200 bits per second and no redundancy: one wrong bit, and the checksum rejects everything. This page tells how the TNC decodes a packet, and how that compares with
[esp32c3-tnc](https://github.com/Fede-26/esp32c3-tnc).

## From sound to bits

1. The converter reads GPIO 26 at 13200 Hz with 8 bits, 11 samples for each bit.
2. A band filter keeps 900 to 2500 Hz.
3. Each sample is multiplied with the one of 446 µs before. After a low-pass filter the sign tells which of the two tones it was. This is cheap: one multiplication instead of the four that compare
   each tone with a sine and a cosine.
4. Five slicers turn the result into bits. Radios change the balance of the two tones, so four of them compare with a level that is a quarter or a half of the signal above or below the middle.
5. Each slicer follows the clock of the sender, as Direwolf does, and looks for frames. The first one with a correct checksum wins, and the copies of the others are dropped.

## FX.25

[FX.25](https://en.wikipedia.org/wiki/FX.25_Forward_Error_Correction) puts a Reed-Solomon code after the frame: with 16 check bytes a receiver corrects 8 wrong bytes, wherever they are. Receivers without FX.25
decode the frame inside as before.

The price is time on the air, about twice as much for a short packet. So reception is always on, and transmission is off until [KISS command 6](../reference/kiss.md#kiss) turns it on.

## Compared with esp32c3-tnc

Both have the same 1200 baud, the same 13200 samples per second, the same circuit and FX.25. They share the idea of several slicers, but not the code.

|                                    | pico_tnc                        | esp32c3-tnc                                     |
| ---------------------------------- | ------------------------------- | ----------------------------------------------- |
| Samples                            | 8 bits                          | 12 bits                                         |
| Tones                              | Product with a delayed sample   | Sine and cosine of each tone                    |
| Clicks                             | No protection                   | A second path that limits them                  |
| Slicers                            | 5                               | 2 paths with 8 each                             |
| Repair of wrong bits               | Only in FX.25                   | Up to two bits in every packet                  |
| 1600 packets with noise            | 741                             | 1002                                            |

[Direwolf](https://github.com/wb2osz/direwolf) 1.7 decodes 658 of the same packets with its standard options, and 879 with `-P A+ -F 1`.

These numbers have limits. The noise is computed, by the same people who wrote the other modem and who tuned it. They come from a computer, where the sound did not pass through the converter
of the chip. No comparison on the air exists yet.
