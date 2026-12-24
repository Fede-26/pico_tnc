#pragma once

#include <stdint.h>

void level_init(void);
void level_update(const uint8_t *samples, int count, bool transmitting, bool receiving);
