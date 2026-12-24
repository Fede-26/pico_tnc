# Set the volume and the transmit level

## Volume of the radio

1. Turn off the battery saving of the radio, which cuts the start of packets.
2. Open the squelch. You hear noise.
3. Turn the volume knob of the radio until the LED says that it is right.

| Volume    | Pico, LED on the board | RP2040-Zero, RGB LED |
| --------- | ---------------------- | -------------------- |
| No audio  | Off                    | Off                  |
| Too low   | Blinks once a second   | Yellow               |
| Right     | Stays on               | Green                |
| Too high  | Blinks fast            | Purple               |

You can close the squelch again, but then the TNC loses the packets that are too weak to open it.

## Transmit level

Resistors set the level: this firmware has no setting for it. You need a second radio, and a dummy load or a free channel.

1. Send a packet from your app and listen to it on the second radio.
2. Compare it with the packets of other stations. Yours should be a little quieter than the loudest ones.
3. Too quiet: replace R7 (220 Ω) with a larger one, up to 1 kΩ. Too loud: replace it with a smaller one.

To adjust it with a knob, put a potentiometer of 10 kΩ between B and GND, and connect C3 to its middle pin instead of to B.

Most radios distort when the level is too high, and then nobody decodes you. With 220 Ω a Baofeng sent 12 packets of 12 that a computer decoded through a second radio.

## Transmit delay

If other stations miss your packets although they sound clean, the radio may cut their start. [Open the console](../tutorials/first-start.md#3-open-the-console) and raise the delay, in steps of
10 ms, up to 120:

```text
TXDELAY 65
```
