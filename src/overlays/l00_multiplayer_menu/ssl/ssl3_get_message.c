/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[4];
    u8 *f4;
} Type2;

typedef struct {
    u8 pad0[0x150];
    union { u64 v; s32 i; } message_size;
    s32 message_type;
    u8 pad15C[0x168 - 0x15C];
    s32 reuse_message;
} Ssl3State;

typedef struct {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    union { s32 i; Type2 *p; } f3C;
    s32 init_num;
    u8 pad44[0x54 - 0x44];
    union { s32 i; Ssl3State *p; } f54;
} SslConnection;

extern void ERR_put_error(int, int, int, int, int);
extern s32 ssl3_read_bytes(SslConnection *, s32, u8 *, s32);
extern void ssl3_send_alert(SslConnection *, s32, s32);
extern s32 buf_mem_grow(Type2 *, s32);
extern s32 ssl3_message_add_bytes(SslConnection *, s32);

/* Reads a handshake message (1 type byte, 3 length bytes, then the body), checking the expected
   type and maximum size. Returns the body length and sets ok, or an error value. */
s64 ssl3_get_message(SslConnection *ssl, s32 state_head, s32 state_body, s32 message_type, u64 max_len, s32 *ok) {
    u8 *buf;
    s32 n;
    s32 err;
    u64 len;
    s64 total;
    s64 remaining;

    if (ssl->f54.p->reuse_message != 0) {
        ssl->f54.p->reuse_message = 0;
        if (message_type >= 0 && ssl->f54.p->message_type != message_type) {
            err = 10;
            ERR_put_error(0x14, 0x8E, 0xF4, 0, 0);
            goto fail;
        }
        *ok = 1;
        return ssl->f54.p->message_size.v;
    }
    buf = ssl->f3C.p->f4;
    if (ssl->state == state_head) {
head:
        n = ssl3_read_bytes(ssl, 0x16, buf + ssl->init_num, 4 - ssl->init_num);
        if (n < 4 - ssl->init_num) {
            if (n <= 0) {
                goto readfail;
            }
            ssl->init_num += n;
            goto head;
        }
        if (message_type >= 0 && buf[0] != message_type) {
            err = 10;
            ERR_put_error(0x14, 0x8E, 0xF4, 0, 0);
            goto fail;
        }
        ssl->f54.p->message_type = buf[0];
        buf++;
        len = ((u64)buf[0] << 16) | ((u64)buf[1] << 8) | buf[2];
        if (max_len < len) {
            err = 0x2F;
            ERR_put_error(0x14, 0x8E, 0x98, 0, 0);
            goto fail;
        }
        if (len != 0 && buf_mem_grow(ssl->f3C.p, len) == 0) {
            ERR_put_error(0x14, 0x8E, 0x807, 0, 0);
            *ok = 0;
            return -1;
        }
        ssl->f54.p->message_size.v = len;
        ssl->state = state_body;
        ssl->init_num = 0;
    }
    total = ssl->f54.p->message_size.v;
    buf = ssl->f3C.p->f4;
    remaining = total;
    if (total > 0) {
body:
        n = ssl3_read_bytes(ssl, 0x16, buf + ssl->init_num, (s32)remaining);
        if (n != (s32)remaining) {
            remaining -= n;
            if (n <= 0) {
                goto readfail;
            }
            ssl->init_num += n;
            goto body;
readfail:
            *ok = 0;
            return ssl3_message_add_bytes(ssl, n);
        }
    }
    *ok = 1;
    return total;
fail:
    ssl3_send_alert(ssl, 2, err);
    *ok = 0;
    return -1;
}
