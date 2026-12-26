/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C59D8). */
typedef struct Ssl2State {
    u8 pad0[0x10];
    s32 f10;
} Ssl2State;

typedef struct Ssl Ssl;
typedef void (*Cb_004C59D8)(Ssl *, s32, s32);

typedef struct SslContext {
    u8 pad0[0x88];
    Cb_004C59D8 f88;
    s32 f8C;
} SslContext;

struct Ssl {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    s32 (*f20)(Ssl *);
    u8 pad24[0x50 - 0x24];
    Ssl2State *f50;
    u8 pad54[0xCC - 0x54];
    Cb_004C59D8 fCC;
    s32 fD0;
    s32 fD4;
    u8 padD8[0xDC - 0xD8];
    SslContext *fDC;
};

extern s32 SSL_state(Ssl *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl2_return_error(Ssl *);
extern s32 *libc_errno_ptr(void);
extern s32 do_ssl_write(Ssl *, s32, s32);

/* Writes application data over an SSL 2 connection, running the handshake first if it has not
   finished. Sends records until all len bytes are out and returns the count, or the failing
   result after saving how much was already sent. */
s32 ssl2_write(Ssl *ssl, s32 buf, s32 len)
{
    Cb_004C59D8 callback = 0;
    s32 callback_arg = 0;
    s32 written;
    s32 result;

    if ((SSL_state(ssl) & 0x3000) && ssl->f1C == 0) {
        if (ssl->f20 == 0) {
            ERR_put_error(0x14, 0x7F, 0x44D, 0, 0);
            return -1;
        }
        result = ssl->f20(ssl);
        if (result < 0) {
            return result;
        }
        if (result == 0) {
            ERR_put_error(0x14, 0x7F, 0xE5, 0, 0);
            return -1;
        }
    }
    if (ssl->fD4 != 0) {
        ssl2_return_error(ssl);
        if (ssl->fD4 != 0) {
            return -1;
        }
    }
    *libc_errno_ptr() = 0;
    ssl->f18 = 1;
    if (len <= 0) {
        return len;
    }
    written = ssl->f50->f10;
    ssl->f50->f10 = 0;
    len -= written;
    for (;;) {
        result = do_ssl_write(ssl, buf + written, len);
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
            ssl->f50->f10 = written;
            return result;
        }
        if (result == len) {
            return written + result;
        }
        len -= result;
        written += result;
    }
}
