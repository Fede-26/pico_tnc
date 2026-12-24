#include "pico/stdlib.h"
#include "tnc.h"
#include "rgb_led.h"

#ifdef RGB_LED_PIN
#include "ws2812.pio.h"

// The audio output uses pio0.
#define LED_PIO pio1

static uint sm;

void rgb_led_init(void)
{
    sm = pio_claim_unused_sm(LED_PIO, true);
    ws2812_program_init(LED_PIO, sm, pio_add_program(LED_PIO, &ws2812_program), RGB_LED_PIN);
}

/* Not more often than every 0.4 ms: the LED takes the pause as the end of a color. */
void rgb_led_put(uint8_t red, uint8_t green, uint8_t blue)
{
    pio_sm_put(LED_PIO, sm, (uint32_t)green << 24 | (uint32_t)red << 16 | (uint32_t)blue << 8);
}
#endif
