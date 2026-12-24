/*
 * Copyright (c) 2026 Fede-26
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include <string.h>
#include "fx25_frame.h"

#define FLAG 0x7e

static int unpack(const uint8_t *block, int size, uint8_t *data)
{
    int i = 0, ones = 0, len = 0, bits = 0, byte = 0;

    while (i < size && block[i] == FLAG) i++;
    for (i *= 8; i < size * 8; i++) {
        int bit = block[i / 8] >> i % 8 & 1;
        if (ones == 5 && !bit) { // bit stuffing
            ones = 0;
            continue;
        }
        if (ones == 5) return len; // the flag at the end
        ones = bit ? ones + 1 : 0;
        byte = byte >> 1 | bit << 7;
        if (++bits == 8) {
            data[len++] = byte;
            bits = 0;
        }
    }
    return 0;
}

int fx25_rx_bit(fx25_rx_t *rx, int bit, uint8_t *data)
{
    rx->recent = rx->recent >> 1 | (uint64_t)bit << 63;
    if (!rx->mode) {
        rx->mode = fx25_match(rx->recent);
        rx->bits = 0;
        return 0;
    }
    uint8_t *byte = &rx->block[rx->bits++ / 8];
    *byte = *byte >> 1 | bit << 7;

    const fx25_mode_t *mode = rx->mode;
    if (rx->bits < (mode->data + mode->check) * 8) return 0;
    rx->mode = NULL;
    return fx25_correct(mode, rx->block) < 0 ? 0 : unpack(rx->block, mode->data, data);
}

typedef struct {
    uint8_t *out;
    int bits;
} pack_t;

static void put(pack_t *p, int bit)
{
    if (p->bits < FX25_BLOCK * 8) {
        uint8_t mask = 1 << p->bits % 8, *byte = &p->out[p->bits / 8];
        *byte = bit ? *byte | mask : *byte & ~mask;
    }
    p->bits++;
}

int fx25_frame(uint8_t *out, const uint8_t *data, int len, int check)
{
    pack_t p = { out + FX25_TAG_LEN, 0 };
    int ones = 0;

    for (int i = 0; i < 8; i++) put(&p, FLAG >> i & 1);
    for (int i = 0; i < len * 8; i++) {
        int bit = data[i / 8] >> i % 8 & 1;
        put(&p, bit);
        ones = bit ? ones + 1 : 0;
        if (ones == 5) {
            put(&p, 0);
            ones = 0;
        }
    }
    for (int i = 0; i < 8; i++) put(&p, FLAG >> i & 1);

    const fx25_mode_t *mode = fx25_choose((p.bits + 7) / 8, check);
    if (!mode) return 0;
    for (int i = 0; p.bits < mode->data * 8; i++) put(&p, FLAG >> i % 8 & 1);
    fx25_encode(mode, p.out);
    for (int i = 0; i < FX25_TAG_LEN; i++) out[i] = mode->tag >> i * 8;
    return FX25_TAG_LEN + mode->data + mode->check;
}
