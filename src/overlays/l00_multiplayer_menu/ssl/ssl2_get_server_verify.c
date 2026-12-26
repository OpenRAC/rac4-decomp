/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C1318 (src/levels/39_multiplayer_menu/L39_004C0E50.c, GPL-3.0), the same code in both games. */

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
typedef struct Ssl2State {
    u8 pad0[0x6C];
    s32 challenge_length;
    u8 challenge[1];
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
/* Reads the SSLv2 server verify message and checks that it echoes the challenge. Returns 1, or
   -1 on error. */
s32 ssl2_get_server_verify(Ssl2Connection *ssl) {
    u8 *buf = ssl->b->buf;
    s32 received;
    if (ssl->state == 0x1060) {
        received = ssl2_read(ssl, buf + ssl->pos, 1 - ssl->pos);
        if (received < 1 - ssl->pos) {
            return ssl2_partial_read(ssl, 0x6E, received);
        }
        ssl->pos = 0;
        ssl->state = 0x1061;
        if (buf[0] != 5) {
            if (buf[0] != 0) {
                ssl2_send_error(ssl, 0);
                ERR_put_error(0x14, 0x6E, 0xD4, 0, 0);
            } else {
                ERR_put_error(0x14, 0x6E, 0xC8, 0, 0);
            }
            return -1;
        }
    }
    received = ssl2_read(ssl, buf + ssl->pos, ssl->p->challenge_length - ssl->pos);
    if (received < ssl->p->challenge_length - ssl->pos) {
        return ssl2_partial_read(ssl, 0x6E, received);
    }
    if (libc_memcmp(buf, ssl->p->challenge, ssl->p->challenge_length)) {
        ssl2_send_error(ssl, 0);
        ERR_put_error(0x14, 0x6E, 0x88, 0, 0);
        return -1;
    }
    return 1;
}
