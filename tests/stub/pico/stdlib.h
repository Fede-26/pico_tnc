#pragma once
// Just enough of the Pico SDK to build the firmware sources on a PC.
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned int uint;

#define __isr
#define GPIO_OUT 1
#define PICO_DEFAULT_LED_PIN 25

void gpio_init(int pin);
void gpio_set_dir(int pin, int out);
void gpio_put(int pin, int value);
