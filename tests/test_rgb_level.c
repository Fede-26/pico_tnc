// The color of the RGB LED for the audio level, the transmission and a packet.
#include "pico/stdlib.h"
#include <math.h>
#include "tnc.h"
#include "level.h"
#include "rgb_led.h"

#define BLOCK 132 // 10 ms

static int color;
void rgb_led_init(void) {}
void rgb_led_put(uint8_t red, uint8_t green, uint8_t blue) { color = !!red << 2 | !!green << 1 | !!blue; }

static int failures;

static void expect(const char *name, double vrms, bool transmitting, bool receiving, int wanted)
{
    uint8_t block[BLOCK];
    double phase = 0;

    level_init();
    for (int n = 0; n < 100; n++) {
        for (int i = 0; i < BLOCK; i++) {
            double v = 127 + sqrt(2) * sin(phase += 2 * M_PI * 1700 / 13200) * vrms / 3.3 * 256;
            block[i] = v < 0 ? 0 : v > 255 ? 255 : v;
        }
        level_update(block, BLOCK, transmitting && n == 99, receiving && n == 99);
    }
    printf("%s %s: %d\n", color == wanted ? "ok  " : "FAIL", name, color);
    failures += color != wanted;
}

int main(void)
{
    // Bits: 4 red, 2 green, 1 blue.
    expect("no audio, off", 0, false, false, 0);
    expect("too low, yellow", 0.1, false, false, 6);
    expect("right, green", 0.38, false, false, 2);
    expect("too high, purple", 0.9, false, false, 5);
    expect("packet, blue", 0.38, false, true, 1);
    expect("transmission, red", 0.38, true, true, 4);
    return failures != 0;
}
