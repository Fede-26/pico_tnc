// The volume LED: steady, slow blink or fast blink for a given audio level.
#include "pico/stdlib.h"
#include <math.h>
#include "tnc.h"
#include "level.h"

#define BLOCK 132 // 10 ms

static int led;
void gpio_init(int pin) {}
void gpio_set_dir(int pin, int out) {}
void gpio_put(int pin, int value) { led = value; }

static int failures;

static double noise(void)
{
    return sqrt(-2 * log((rand() + 1.) / (RAND_MAX + 2.))) * cos(2 * M_PI * rand() / RAND_MAX);
}

// Feeds one second of audio, then counts for five seconds.
static void expect(const char *name, double vrms, bool tone, bool transmit, int on_percent, int blinks)
{
    uint8_t block[BLOCK];
    double phase = 0;
    int on = 0, rises = 0, before = 0;

    level_init();
    for (int n = 0; n < 600; n++) {
        bool tx = transmit && n >= 100;
        for (int i = 0; i < BLOCK; i++) {
            double x = tone ? sqrt(2) * sin(phase += 2 * M_PI * 1700 / 13200) : noise();
            double v = 127 + x * (tx ? 1 : vrms) / 3.3 * 256;
            block[i] = v < 0 ? 0 : v > 255 ? 255 : v;
        }
        if (n == 100) before = led;
        level_update(block, BLOCK, tx, false);
        if (n >= 100) {
            on += led;
            rises += led && !before;
            before = led;
        }
    }
    bool ok = abs(on / 5 - on_percent) <= 2 && abs(rises - blinks) <= 1;
    printf("%s %s, %.2f V: on %d%%, %d blinks\n", ok ? "ok  " : "FAIL", name, vrms, on / 5, rises);
    failures += !ok;
}

int main(void)
{
    for (int tone = 0; tone < 2; tone++) {
        const char *name = tone ? "tone" : "noise";
        expect(name, 0, tone, false, 0, 0);
        expect(name, 0.05, tone, false, 50, 5);
        expect(name, 0.15, tone, false, 50, 5);
        expect(name, 0.25, tone, false, 100, 0);
        expect(name, 0.55, tone, false, 100, 0);
        expect(name, 0.7, tone, false, 50, 50);
        expect(name, 1.1, tone, false, 50, 50);
    }
    expect("keeps the reading while transmitting", 0.38, false, true, 100, 0);
    return failures != 0;
}
