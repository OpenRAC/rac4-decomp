/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Ssl3State {
    u8 pad0[0xA4];
    s32 fA4;
    s32 fA8;
    s32 fAC;
    u8 padB0[0xE8 - 0xB0];
    s32 fE8;
    s32 fEC;
    s32 fF0;
    s32 fF4;
} Ssl3State;

typedef struct Ssl {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x4];
    s32 f18;
    u8 pad1C[0x54 - 0x1C];
    s32 f54;
} Ssl;

extern s32 *func_0011A1A0(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 bio_write(s32, s32, s32);

/* Flushes the buffered SSL 3 record to the write BIO. The type and buffer must match the pending
   write; returns the saved byte count when done, else the write result. */
s32 ssl3_write_pending(Ssl *ssl, s32 type, s32 buf, s32 len) {
    Ssl3State *state;
    s32 written;

    state = ((Ssl3State *)ssl->f54);
    if (len < state->fE8 || state->fF4 != buf || state->fEC != type) {
        ERR_put_error(0x14, 0xA0, 0x7F, 0, 0);
        return -1;
    }
    while (1) {
        *func_0011A1A0() = 0;
        if (ssl->f10 != 0) {
            ssl->f18 = 2;
            written = bio_write(ssl->f10, ((Ssl3State *)ssl->f54)->fAC + ((Ssl3State *)ssl->f54)->fA8, ((Ssl3State *)ssl->f54)->fA4);
        } else {
            ERR_put_error(0x14, 0xA0, 0x80, 0, 0);
            written = -1;
        }
        if (written == ((Ssl3State *)ssl->f54)->fA4) {
            ((Ssl3State *)ssl->f54)->fA4 = 0;
            ssl->f18 = 1;
            return ((Ssl3State *)ssl->f54)->fF0;
        }
        if (written <= 0) {
            return written;
        }
        ((Ssl3State *)ssl->f54)->fA8 += written;
        ((Ssl3State *)ssl->f54)->fA4 -= written;
    }
}
