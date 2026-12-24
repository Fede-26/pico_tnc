// Audio to packets: clean and noisy AFSK, equal tones and one tone 6 dB weaker.
#include "pico/stdlib.h"
#include <math.h>
#include "tnc.h"
#include "ax25.h"
#include "decode.h"
#include "kiss.h"
#include "tty.h"

#define PACKETS 100

tnc_t tnc[PORT_N];
tty_t tty[TTY_N];
uint32_t __tnc_time;

static int kiss_n, queue_n;
void gpio_put(int pin, int value) {}
void tty_write(tty_t *ttyp, uint8_t const *data, int len) {}
void tty_write_char(tty_t *ttyp, uint8_t ch) {}
void tty_write_str(tty_t *ttyp, uint8_t const *str) {}
bool ax25_InQ_HasRoom(void) { return queue_n < 7; } // the emulated TNC never reads here
void ax25_InQ_Insert(const uint8_t *packet, int len) { queue_n++; }
void kiss_output(tty_t *ttyp, const uint8_t *data, int len) { kiss_n += len == 80; }

int ax25_fcs(uint32_t crc, const uint8_t *data, int len)
{
    crc = 0xffff;
    for (int i = 0; i < len; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) crc = crc & 1 ? crc >> 1 ^ 0x8408 : crc >> 1;
    }
    return crc ^ 0xffff;
}

static long hole_at;
static double phase, bit_end, mark, space, sigma;
static long samples;
static int tone, ones;
static int check, hole; // FX.25 check bytes, and samples without tones in each packet

static void send_bit(int bit)
{
    if (!bit) tone ^= 1;
    for (bit_end += SAMPLING_N; samples < bit_end; samples++) {
        double noise = sqrt(-2 * log((rand() + 1.) / (RAND_MAX + 2.))) * cos(2 * M_PI * rand() / RAND_MAX);
        phase += 2 * M_PI * (tone ? 1200 : 2200) / SAMPLING_RATE;
        double tones = hole && samples > hole_at && samples < hole_at + hole ? 0 : 1;
        double v = 128 + tones * (tone ? mark : space) * sin(phase) + sigma * noise;
        demodulator(&tnc[0], v < 0 ? 0 : v > 255 ? 255 : v);
        if (samples % 132 == 0) __tnc_time++;
    }
}

static void send_byte_bits(int byte, bool stuff)
{
    for (int i = 0; i < 8; i++) {
        int bit = byte >> i & 1;
        send_bit(bit);
        ones = bit ? ones + 1 : 0;
        if (stuff && ones == 5) { send_bit(0); ones = 0; }
    }
}

static int failures;

static void expect(const char *name, double mark_level, double space_level, double noise, int at_least)
{
    static const filter_param_t lpf = { FIR_LPF_N, SAMPLING_RATE, 0, 1200 };
    static const filter_param_t bpf = { FIR_BPF_N, SAMPLING_RATE, 900, 2500 };
    tnc_t *tp = &tnc[0];

    memset(tp, 0, sizeof *tp);
    filter_init(&tp->lpf, filter_coeff(&lpf), FIR_LPF_N);
    filter_init(&tp->bpf, filter_coeff(&bpf), FIR_BPF_N);
    tty[0].kiss_mode = true;
    srand(1);
    mark = mark_level;
    space = space_level;
    sigma = noise;
    kiss_n = queue_n = 0;

    for (int n = 0; n < PACKETS; n++) {
        uint8_t packet[82];
        for (int i = 0; i < 80; i++) packet[i] = rand();
        int fcs = ax25_fcs(0, packet, 80);
        packet[80] = fcs;
        packet[81] = fcs >> 8;
        for (int i = 0; i < 30; i++) send_byte_bits(AX25_FLAG, false);
        ones = 0;
        hole_at = samples + 4000 + rand() % 2000;
        uint8_t block[FX25_MOST];
        int len = check ? fx25_frame(block, packet, 82, check) : 0;
        for (int i = 0; i < len; i++) send_byte_bits(block[i], false);
        for (int i = 0; i < 82 && !len; i++) send_byte_bits(packet[i], true);
        for (int i = 0; i < 2; i++) send_byte_bits(AX25_FLAG, false);
    }
    bool ok = kiss_n >= at_least && kiss_n <= PACKETS;
    printf("%s %s: %d of %d packets\n", ok ? "ok  " : "FAIL", name, kiss_n, PACKETS);
    failures += !ok;
}

int main(void)
{
    expect("clean", 50, 50, 0, PACKETS);
    expect("quiet", 8, 8, 0, PACKETS);
    expect("noisy", 50, 50, 15, 98);
    expect("2200 Hz 6 dB weaker", 50, 25, 10, 98);
    expect("1200 Hz 6 dB weaker", 25, 50, 10, 98);
    check = 16;
    expect("FX.25", 50, 50, 0, PACKETS);
    hole = 260; // 20 ms
    expect("FX.25 with a hole of 20 ms", 50, 50, 5, 95);
    check = 32;
    hole = 500;
    expect("FX.25 with 32 check bytes and a hole of 38 ms", 50, 50, 5, 95);
    return failures != 0;
}
