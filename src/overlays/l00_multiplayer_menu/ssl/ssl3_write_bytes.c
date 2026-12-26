/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C91C0). */
typedef struct Ssl3State {
    u8 pad0[0xE4];
    s32 wnum;
} Ssl3State;

typedef struct Ssl Ssl;
typedef void (*Cb_004C91C0)(Ssl *, s32, s32);

typedef struct SslContext {
    u8 pad0[0x88];
    Cb_004C91C0 f88;
    s32 f8C;
} SslContext;

struct Ssl {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    s32 (*f20)(Ssl *);
    u8 pad24[0x54 - 0x24];
    Ssl3State *f54;
    u8 pad58[0xCC - 0x58];
    Cb_004C91C0 fCC;
    s32 fD0;
    u8 padD4[0xDC - 0xD4];
    SslContext *fDC;
    u8 padE0[0x110 - 0xE0];
    u32 f110;
};

extern s32 SSL_state(Ssl *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl3_write_record(Ssl *, s32, s32, s32);
extern void ssl3_update_finished_digests(Ssl *, s32, s32);

/* Writes len bytes as SSL 3 records of the given content type, completing the handshake first if
   needed. Returns the number of bytes sent, or the failing result. */
s32 ssl3_write_bytes(Ssl *ssl, s32 type, s32 buf, s32 len)
{
    Cb_004C91C0 callback = 0;
    s32 callback_arg = 0;
    s32 written;
    s32 result;
    s32 chunk;

    ssl->f18 = 1;
    written = ssl->f54->wnum;
    ssl->f54->wnum = 0;
    if ((SSL_state(ssl) & 0x3000) && ssl->f1C == 0) {
        if (ssl->f20 == 0) {
            ERR_put_error(0x14, 0x9F, 0x44D, 0, 0);
            return -1;
        }
        result = ssl->f20(ssl);
        if (result < 0) {
            return result;
        }
        if (result == 0) {
            ERR_put_error(0x14, 0x9F, 0xE5, 0, 0);
            return -1;
        }
    }
    len -= written;
    for (;;) {
        chunk = buf + written;
        result = ssl3_write_record(ssl, type, chunk, ssl->f110 < len ? ssl->f110 : len);
        if (ssl->f1C == 0) {
            if (ssl->fCC != 0) {
                callback = ssl->fCC;
                callback_arg = ssl->fD0;
            } else if (ssl->fDC->f88 != 0) {
                callback_arg = ssl->fDC->f8C;
                callback = ssl->fDC->f88;
            }
            if (callback != 0) {
                callback(ssl, 8, callback_arg);
            }
        }
        if (result <= 0) {
            ssl->f54->wnum = written;
            return result;
        }
        if (type == 0x16) {
            ssl3_update_finished_digests(ssl, chunk, result);
        }
        if (result == len) {
            return written + result;
        }
        len -= result;
        written += result;
    }
}
