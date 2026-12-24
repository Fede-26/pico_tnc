#include "pico/stdlib.h"
#include "tnc.h"
#include "level.h"
#include "rgb_led.h"

/*
 * Shows on the LED of the board whether the volume of the radio is right:
 *   steady: right, slow blink: too low, fast blink: too high, off: no audio.
 * An RGB LED also takes the place of the LEDs for transmission and carrier:
 *   green: right, yellow: too low, purple: too high, off: no audio,
 *   red: transmitting, blue: receiving a packet.
 *
 * The levels are the variance of the 8 bit samples, where one step is 12.9 mV.
 * They leave a margin on both sides of what the demodulator can decode.
 */
#define LEVEL_SILENCE 4     // 0.03 V rms, a closed squelch
#define LEVEL_LOW 240       // 0.2 V rms
#define LEVEL_HIGH 2162     // 0.6 V rms

#define WINDOW 32           // blocks of 10 ms: long enough for a steady reading of noise

#if PORT_N != 1 || ADC_BIT != 8
#error "The level indicator reads one port with 8 bit samples"
#endif

#define BRIGHT 24           // of 255: the LED is close to the eye

enum LEVEL { SILENT, LOW, GOOD, HIGH };

static enum LEVEL level;
static uint32_t sum, squares, clipped, total;
static uint8_t blocks, ticks;

static enum LEVEL level_measure(void)
{
    uint32_t mean_square = squares / total;
    uint32_t variance = mean_square - (uint64_t)sum * sum / ((uint64_t)total * total);

    // Clipping lowers the rms of a loud signal, so it counts by itself.
    if (variance > LEVEL_HIGH || clipped * 50 > total) return HIGH;
    if (variance >= LEVEL_LOW) return GOOD;
    if (variance >= LEVEL_SILENCE) return LOW;
    return SILENT;
}

static void level_reset(void)
{
    sum = squares = clipped = total = blocks = 0;
}

void level_init(void)
{
#ifdef RGB_LED_PIN
    rgb_led_init();
#else
    gpio_init(LEVEL_LED_PIN);
    gpio_set_dir(LEVEL_LED_PIN, GPIO_OUT);
#endif
    level = SILENT;
    level_reset();
}

/* Call it with each block of 10 ms: the blinking counts them. */
void level_update(const uint8_t *samples, int count, bool transmitting, bool receiving)
{
    // The radio is mute while it transmits, so keep the last reading.
    if (transmitting) {
        level_reset();
    } else {
        for (int i = 0; i < count; i++) {
            uint32_t v = samples[i];
            sum += v;
            squares += v * v;
            if (v < 3 || v > 252) clipped++;
        }
        total += count;
        if (++blocks >= WINDOW) {
            level = level_measure();
            level_reset();
        }
    }

#ifdef RGB_LED_PIN
    if (transmitting) rgb_led_put(BRIGHT, 0, 0);
    else if (receiving) rgb_led_put(0, 0, BRIGHT);
    else if (level == GOOD) rgb_led_put(0, BRIGHT, 0);
    else if (level == LOW) rgb_led_put(BRIGHT, BRIGHT / 2, 0);
    else if (level == HIGH) rgb_led_put(BRIGHT, 0, BRIGHT);
    else rgb_led_put(0, 0, 0);
#else
    if (++ticks >= 100) ticks = 0;
    gpio_put(LEVEL_LED_PIN, level == GOOD || (level == LOW && ticks < 50) || (level == HIGH && ticks % 10 < 5));
#endif
}
