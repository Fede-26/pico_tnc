/*
 * Copyright (c) 2026 Fede-26
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#pragma once
/* AX.25 frames in FX.25 blocks, both ways. */
#include "fx25.h"

#define FX25_TAG_LEN 8
#define FX25_MOST (FX25_TAG_LEN + FX25_BLOCK)

typedef struct {
    uint64_t recent;
    const fx25_mode_t *mode; // of the block that arrives now, or NULL
    uint16_t bits;
    uint8_t block[FX25_BLOCK];
} fx25_rx_t;

/* Takes a bit after NRZI. At the end of a good block writes the frame with its FCS to
 * data, which must have room for FX25_BLOCK bytes, and returns its length. Otherwise 0. */
int fx25_rx_bit(fx25_rx_t *rx, int bit, uint8_t *data);

/* Writes tag, data and check bytes for a frame with its FCS. They go out as they are, without
 * bit stuffing. Returns the length, or 0 if the frame is too long for a block. */
int fx25_frame(uint8_t *out, const uint8_t *data, int len, int check);
