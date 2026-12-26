/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
/* Ported from func_L39_004C1478 in OpenRAC rac3-decomp (src/levels/39_multiplayer_menu/L39_004C0E50.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
struct Ssl2Connection;
extern s32 ssl2_read(struct Ssl2Connection *, u8 *, s32);
extern s32 ssl2_partial_read(struct Ssl2Connection *, s32, s32);
extern void ssl2_send_error(struct Ssl2Connection *, s32);
typedef struct Ssl2State {
    u8 pad0[0x6C];
    s32 len;
    u8 data[1];
} Ssl2State;
typedef struct MessageBuffer {
    s32 pad0;
    u8 *buf;
} MessageBuffer;
typedef struct Ssl2Connection {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    MessageBuffer *b;
    s32 pos;
    u8 pad44[0x50 - 0x44];
    Ssl2State *p;
} Ssl2Connection;
extern s32 ssl2_read(Ssl2Connection *, u8 *, s32);
extern s32 ssl2_partial_read(Ssl2Connection *, s32, s32);
extern void ssl2_send_error(Ssl2Connection *, s32);
extern s32 libc_memcmp(void *, void *, s32);

typedef struct V_004C1478 {
    u8 b[16];
} V_004C1478;

typedef struct P_004C1478 {
    u8 pad0[0x44];
    s32 len;
    V_004C1478 data;
} P_004C1478;

typedef struct B_004C1478 {
    s32 pad0;
    u8 *buf;
} B_004C1478;

struct S_004C1478;
typedef void (*CB_004C1478)(struct S_004C1478 *, s32, s32);

typedef struct D_004C1478 {
    u8 pad0[0x7C];
    CB_004C1478 cb;
} D_004C1478;

typedef struct S_004C1478 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    B_004C1478 *b;
    s32 pos;
    u8 pad44[0x5C - 0x44];
    s32 x5C;
    u8 pad60[0xB0 - 0x60];
    s32 p;
    u8 padB4[0xC0 - 0xB4];
    CB_004C1478 cb;
    u8 padC4[0xDC - 0xC4];
    D_004C1478 *d;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
} S_004C1478;

/* Reads the SSLv2 server finished message, handles a certificate request, and checks or saves
   the session id. Returns 1, or -1 on error. */
s32 ssl2_get_server_finished(S_004C1478 *ssl) {
    u8 *buf = ssl->b->buf;
    s32 received;
    CB_004C1478 info_callback;

    if (ssl->state == 0x1070) {
        received = ssl2_read((Ssl2Connection *)ssl, buf + ssl->pos, 1 - ssl->pos);
        if (received < 1 - ssl->pos) {
            return ssl2_partial_read((Ssl2Connection *)ssl, 0x6C, received);
        }
        ssl->pos = received;
        if (buf[0] == 7) {
            ssl->state = 0x1091;
            if (ssl->cb != 0) {
                info_callback = ssl->cb;
            } else {
                info_callback = ssl->d->cb;
            }
            if (info_callback) {
                info_callback(ssl, 0x1001, 1);
            }
            ssl->state = 0x1050;
            return 1;
        }
        if (buf[0] != 6) {
            if (buf[0] != 0) {
                ssl2_send_error((Ssl2Connection *)ssl, 0);
                ERR_put_error(0x14, 0x6C, 0xD4, 0, 0);
            } else {
                ERR_put_error(0x14, 0x6C, 0xC8, 0, 0);
            }
            return -1;
        }
        ssl->pos = 0;
        ssl->state = 3;
    }
    received = ssl2_read((Ssl2Connection *)ssl, buf + ssl->pos, 16 - ssl->pos);
    if (received < 16 - ssl->pos) {
        return ssl2_partial_read((Ssl2Connection *)ssl, 0x6C, received);
    }
    if (ssl->x5C != 0) {
        if (!(ssl->flags & 1)) {
            if (libc_memcmp(buf, &((P_004C1478 *)ssl->p)->data, ((P_004C1478 *)ssl->p)->len)) {
                ssl2_send_error((Ssl2Connection *)ssl, 0);
                ERR_put_error(0x14, 0x6C, 0xE7, 0, 0);
                return -1;
            }
        }
    } else {
        ((P_004C1478 *)ssl->p)->len = 16;
        ((P_004C1478 *)ssl->p)->data = *(V_004C1478 *)buf;
    }
    return 1;
}
