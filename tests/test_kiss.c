// KISS frames: which bytes from the host reach the transmitter, and what the host gets.
#include "pico/stdlib.h"
#include "tnc.h"
#include "kiss.h"
#include "send.h"
#include "tty.h"

tnc_t tnc[PORT_N];
uint32_t __tnc_time;

static int queue_free = SEND_QUEUE_LEN;
int send_queue_free(tnc_t *tp) { return queue_free; }

static const char *input;
static int input_len;
bool tty_getch(tty_t *ttyp, int *ch)
{
    if (!input_len) return false;
    *ch = (uint8_t)*input++;
    input_len--;
    return true;
}

static uint8_t host[4096];
static int host_len, host_space;
int tty_write_space(tty_t *ttyp) { return host_space - host_len; }
void tty_write(tty_t *ttyp, uint8_t const *data, int len)
{
    memcpy(host + host_len, data, len);
    host_len += len;
}

static uint8_t sent[16][KISS_PACKET_LEN];
static int sent_len[16];
static int sent_n;

bool send_packet(tnc_t *tp, uint8_t *data, int len)
{
    memcpy(sent[sent_n], data, len);
    sent_len[sent_n++] = len;
    return true;
}

static tty_t port;
static int failures;

static void feed(const char *bytes, int len)
{
    for (int i = 0; i < len; i++) kiss_input(&port, (uint8_t)bytes[i]);
}

static void check(const char *name, bool ok)
{
    printf("%s %s\n", ok ? "ok  " : "FAIL", name);
    failures += !ok;
}

static void start(void)
{
    memset(&port, 0, sizeof port);
    sent_n = 0;
}

static void expect(const char *name, int n, const char *const *packets)
{
    bool ok = sent_n == n;
    for (int i = 0; ok && i < n; i++)
        ok = sent_len[i] == (int)strlen(packets[i]) && !memcmp(sent[i], packets[i], sent_len[i]);
    printf("%s %s: %d of %d packets\n", ok ? "ok  " : "FAIL", name, sent_n, n);
    failures += !ok;
}

#define FEED(s) feed(s, sizeof(s) - 1)
#define EXPECT(name, ...) do { const char *const p[] = { __VA_ARGS__ }; expect(name, sizeof p / sizeof *p, p); } while (0)

int main(void)
{
    start(); FEED("\xc0\0one\xc0" "\xc0\0two\xc0");
    EXPECT("a FEND on each side", "one", "two");

    start(); FEED("\xc0\0one\xc0\0two\xc0\0three\xc0");
    EXPECT("one FEND between frames", "one", "two", "three");

    start(); FEED("\xc0\xc0\0one\xc0" "\xc0\0two\xc0");
    EXPECT("an extra FEND first", "one", "two");

    start(); FEED("noise\xc0\0one\xc0\xc0\xc0\0two\xc0");
    EXPECT("noise, then several FENDs", "one", "two");

    start(); FEED("\xc0\0a\xdb\xdc" "b\xdb\xdd" "c\xc0");
    EXPECT("escaped bytes", "a\xc0" "b\xdb" "c");

    start(); FEED("\xc0\0");
    for (int i = 0; i < KISS_PACKET_LEN + 10; i++) FEED("x");
    FEED("\xc0\0one\xc0" "\xc0\0two\xc0");
    EXPECT("a frame after one that is too long", "one", "two");

    start(); FEED("\xc0\0cut\xdb\xc0\0one\xc0");
    EXPECT("a frame cut inside an escape", "one");

    start(); input = "\xc0\0one\xc0"; input_len = 6;
    queue_free = KISS_PACKET_LEN; kiss_poll(&port);
    check("no input is read while the send queue is full", input_len == 6 && sent_n == 0);
    queue_free = SEND_QUEUE_LEN; kiss_poll(&port);
    EXPECT("the frame goes out when there is room", "one");

    host_space = sizeof host;
    kiss_output(&port, (const uint8_t *)"a\xc0" "b\xdb", 4);
    check("escaped output", host_len == 9 && !memcmp(host, "\xc0\0a\xdb\xdc" "b\xdb\xdd\xc0", 9));

    host_space = host_len + 5;
    kiss_output(&port, (const uint8_t *)"four", 4);
    check("a frame that does not fit is dropped whole", host_len == 9);

    start();
    static const struct { const char *text; int len, value; } hardware[] = {
        { "\xc0\x06" "fx25=16\xc0", 10, 16 }, { "\xc0\x06" "fx25=17\xc0", 10, 16 }, { "\xc0\x06" "fx25=\xc0", 8, 16 },
        { "\xc0\x06" "fx25=640\xc0", 11, 16 }, { "\xc0\x06" "fx25=6x\xc0", 10, 16 }, { "\xc0\x06" "fx25=64\xc0", 10, 64 }, { "\xc0\x06" "fx25=0\xc0", 9, 0 },
    };
    bool right = true;
    for (int i = 0; i < 7; i++) {
        feed(hardware[i].text, hardware[i].len);
        right &= tnc[0].fx25_check == hardware[i].value;
    }
    check("FX.25 on and off", right);
    return failures != 0;
}
