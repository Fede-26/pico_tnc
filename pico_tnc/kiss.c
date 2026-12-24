/*
Copyright (c) 2021, Kazuhisa Yokota, JN1DFF
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:
* Redistributions of source code must retain the above copyright notice, 
  this list of conditions and the following disclaimer.
* Redistributions in binary form must reproduce the above copyright notice, 
  this list of conditions and the following disclaimer in the documentation 
  and/or other materials provided with the distribution.
* Neither the name of the <organization> nor the names of its contributors 
  may be used to endorse or promote products derived from this software 
  without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL <COPYRIGHT HOLDER> BE LIABLE FOR ANY
DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"

#include "kiss.h"
#include "tnc.h"
#include "send.h"
#include "tty.h"

#define FEND 0xc0
#define FESC 0xdb
#define TFEND 0xdc
#define TFESC 0xdd

#define KISS_PACKET_LEN 1024

enum KISS_COMM {
    KISS_DATA = 0,
    KISS_TXDLY,
    KISS_PERSISTENCE,
    KISS_SLOTTIME,
    KISS_TAIL,
    KISS_FULLDPLX,
    KISS_SETHARDWARE,
};

void kiss_packet(tty_t *ttyp)
{
    if (ttyp->kiss_idx == 0) return; // packet length == 0

    int type = ttyp->kiss_buf[0]; // kiss type indicator

    if (type == 0xff) {
    
        // Never exit kiss mode once assigned.

        // // exit kiss mode if user has flipped the kiss switch 
        // if( gpio_get(KISS_SELECT_GPIO) == true)
        //     ttyp->kiss_mode = 0;
        return;
    }

    if (ttyp->kiss_idx < 2) return;

    int port = type >> 4;   // port No.
    int comm = type & 0x0f;  // command

    if (port >= PORT_N) return;

    tnc_t *tp = &tnc[port];
    int val = ttyp->kiss_buf[1];

    // kiss command
    switch (comm) {

        case KISS_DATA:
            // send kiss packet
            send_packet(tp, &ttyp->kiss_buf[1], ttyp->kiss_idx - 1); // delete kiss type byte
            break;

        case KISS_TXDLY:
            // tp->ax25_parms[KISS_TXDELAY] = val; /* Don't let kiss change use tnc defaults */
            break;

        case KISS_PERSISTENCE:
            // tp->ax25_parms[KISS_P] = val; /* Don't let kiss change use tnc defaults */
            break;

        case KISS_SLOTTIME:
            // tp->ax25_parms[KISS_SLOT] = val; /* Don't let kiss change use tnc defaults */
            break;

        case KISS_FULLDPLX:
            tp->ax25_parms[KISS_FULLDUPLEX] = val;
            break;

        case KISS_SETHARDWARE: {
            // text: fx25=0 (off), fx25=16, fx25=32 or fx25=64 check bytes. Lasts until a restart.
            static const char name[] = "fx25=";
            int n = ttyp->kiss_idx - 1;
            if (n < sizeof(name) || n > sizeof(name) + 1 || memcmp(&ttyp->kiss_buf[1], name, sizeof(name) - 1)) break;
            int check = 0;
            for (int i = sizeof(name); i <= n; i++) {
                int digit = ttyp->kiss_buf[i] - '0';
                check = digit < 0 || digit > 9 ? 100 : check * 10 + digit;
            }
            if (check == 0 || check == 16 || check == 32 || check == 64) tp->fx25_check = check;
            break;
        }
    }
}

void kiss_input(tty_t * ttyp, int ch)
{
    switch (ttyp->kiss_state) {

        case KISS_OUTSIDE:
            if (ch == FEND) {
                ttyp->kiss_idx = 0;
                ttyp->kiss_timeout = tnc_time();
                ttyp->kiss_state = KISS_INSIDE;
            }
            break;

        case KISS_INSIDE:

            switch (ch) {
                case FEND:
                    kiss_packet(ttyp);      // send kiss packet
                    // This FEND may also be the first of the next frame. Going back to
                    // KISS_OUTSIDE here lost every frame after a single extra FEND.
                    ttyp->kiss_idx = 0;
                    break;

                case FESC:
                    ttyp->kiss_state = KISS_FESC;
                    break;

                default:
                    if (ttyp->kiss_idx >= KISS_PACKET_LEN) {
                        ttyp->kiss_state = KISS_ERROR;
                        break;
                    }
                    ttyp->kiss_buf[ttyp->kiss_idx++] = ch;
            }
            break;

        case KISS_FESC:

            if (ch == FEND) { // broken escape, drop the frame
                ttyp->kiss_idx = 0;
                ttyp->kiss_state = KISS_INSIDE;
                break;
            }

            switch (ch) {
                case TFEND:
                    ch = FEND;
                    break;
                    
                case TFESC:
                    ch = FESC;
                    break;
            }

            if (ttyp->kiss_idx >= KISS_PACKET_LEN) {
                ttyp->kiss_state = KISS_ERROR;
                break;
            }

            ttyp->kiss_buf[ttyp->kiss_idx++] = ch;
            ttyp->kiss_state = KISS_INSIDE;
            break;

        case KISS_ERROR:
            // discard chars until FEND
            if (ch == FEND) {
                ttyp->kiss_idx = 0;
                ttyp->kiss_state = KISS_INSIDE;
            }
    }
}

#define KISS_POLL_MAX 256   // bytes per pass, so the main loop keeps its pace

void kiss_poll(tty_t *ttyp)
{
    int ch;

    for (int i = 0; i < KISS_POLL_MAX; i++) {
        // A frame that finds the send queue full is lost. Leave it in the input
        // buffer instead: when that fills up, USB makes the host wait.
        for (int port = 0; port < PORT_N; port++) {
            if (send_queue_free(&tnc[port]) < KISS_PACKET_LEN + 4) return;
        }
        if (!tty_getch(ttyp, &ch)) return;
        kiss_input(ttyp, ch);
    }
}

/* data: a received packet without its FCS */
void kiss_output(tty_t *ttyp, const uint8_t *data, int len)
{
    static uint8_t frame[2 * DATA_LEN + 3]; // every byte escaped, two FEND and the type
    int n = 0;

    frame[n++] = FEND;
    frame[n++] = 0; // kiss type, data frame. Both ports report as 0 for now

    for (int i = 0; i < len; i++) {
        switch (data[i]) {
            case FEND:
                frame[n++] = FESC;
                frame[n++] = TFEND;
                break;

            case FESC:
                frame[n++] = FESC;
                frame[n++] = TFESC;
                break;

            default:
                frame[n++] = data[i];
        }
    }

    frame[n++] = FEND;

    // KISS has no checksum: the host cannot tell a cut frame from a good one.
    if (tty_write_space(ttyp) >= n) tty_write(ttyp, frame, n);
}
