# Solve a problem

## The LED blinks fast at every volume

C1 between R1 and GPIO 26 is missing or not connected. Without it the input rests near 3 V instead of 1.65 V.

## It receives nothing

- The LED stays off: open the squelch, check the cable, and check that the plug sits deep enough.
- The LED shows a good volume: listen for packets. APRS uses 144.800 MHz in Europe and 144.390 MHz in North America.
- The app shows nothing: check that the TNC is in [KISS mode](connect-an-app.md), and that no other program has the port open.

## The radio transmits all the time

Unplug it. Look for a short circuit around Q1, and check that the two sleeves of a Baofeng cable do not touch.

## Nobody decodes my packets

- Listen on a second radio. Too loud and too quiet both fail: see [the transmit level](set-the-levels.md#transmit-level).
- Raise `TXDELAY`.
- A buzz under the packets: join the grounds in one place, and move the wires of the audio away from the antenna.
- If you turned FX.25 on, turn it off to compare.

## The console shows nothing

- The TNC may be in KISS mode, which is silent.
- A new Pico waits for `*` and for nothing else.
- Disconnect the program that uses the port: `lsof PORT`.

## The settings are gone after a restart

They are saved only when `TXDELAY` changes. Change it last, and wait for `Saving Ram Data to Flash`.
