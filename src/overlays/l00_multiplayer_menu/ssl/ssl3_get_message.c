/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[4];
    u8 *f4;
} Type2;

typedef struct {
    u8 pad0[0x150];
    union { u64 v; s32 i; } f150;
    s32 f158;
    u8 pad15C[0x168 - 0x15C];
    s32 f168;
} Type3;

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[0x3C - 0x34];
    union { s32 i; Type2 *p; } f3C;
    s32 f40;
    u8 pad44[0x54 - 0x44];
    union { s32 i; Type3 *p; } f54;
} Type1;

extern void ERR_put_error(int, int, int, int, int);
extern s32 ssl3_read_bytes(Type1 *, s32, u8 *, s32);
extern void ssl3_send_alert(Type1 *, s32, s32);
extern s32 func_L00_00516FC0(Type2 *, s32);
extern s32 func_L00_00528540(Type1 *, s32);

/* Reads a handshake message (1 type byte, 3 length bytes, then the body), checking the expected
   type and maximum size. Returns the body length and sets ok, or an error value. */
s64 ssl3_get_message(Type1 *ssl, s32 state_head, s32 state_body, s32 message_type, u64 max_len, s32 *ok) {
    u8 *buf;
    s32 n;
    s32 err;
    u64 len;
    s64 total;
    s64 remaining;

    if (ssl->f54.p->f168 != 0) {
        ssl->f54.p->f168 = 0;
        if (message_type >= 0 && ssl->f54.p->f158 != message_type) {
            err = 10;
            ERR_put_error(0x14, 0x8E, 0xF4, 0, 0);
            goto fail;
        }
        *ok = 1;
        return ssl->f54.p->f150.v;
    }
    buf = ssl->f3C.p->f4;
    if (ssl->f30 == state_head) {
head:
        n = ssl3_read_bytes(ssl, 0x16, buf + ssl->f40, 4 - ssl->f40);
        if (n < 4 - ssl->f40) {
            if (n <= 0) {
                goto readfail;
            }
            ssl->f40 += n;
            goto head;
        }
        if (message_type >= 0 && buf[0] != message_type) {
            err = 10;
            ERR_put_error(0x14, 0x8E, 0xF4, 0, 0);
            goto fail;
        }
        ssl->f54.p->f158 = buf[0];
        buf++;
        len = ((u64)buf[0] << 16) | ((u64)buf[1] << 8) | buf[2];
        if (max_len < len) {
            err = 0x2F;
            ERR_put_error(0x14, 0x8E, 0x98, 0, 0);
            goto fail;
        }
        if (len != 0 && func_L00_00516FC0(ssl->f3C.p, len) == 0) {
            ERR_put_error(0x14, 0x8E, 0x807, 0, 0);
            *ok = 0;
            return -1;
        }
        ssl->f54.p->f150.v = len;
        ssl->f30 = state_body;
        ssl->f40 = 0;
    }
    total = ssl->f54.p->f150.v;
    buf = ssl->f3C.p->f4;
    remaining = total;
    if (total > 0) {
body:
        n = ssl3_read_bytes(ssl, 0x16, buf + ssl->f40, (s32)remaining);
        if (n != (s32)remaining) {
            remaining -= n;
            if (n <= 0) {
                goto readfail;
            }
            ssl->f40 += n;
            goto body;
readfail:
            *ok = 0;
            return func_L00_00528540(ssl, n);
        }
    }
    *ok = 1;
    return total;
fail:
    ssl3_send_alert(ssl, 2, err);
    *ok = 0;
    return -1;
}
