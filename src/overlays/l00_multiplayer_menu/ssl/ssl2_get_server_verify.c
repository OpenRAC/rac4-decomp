/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C1318 (src/levels/39_multiplayer_menu/L39_004C0E50.c, GPL-3.0), the same code in both games. */

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
typedef struct P_004C1318 {
    u8 pad0[0x6C];
    s32 challenge_length;
    u8 challenge[1];
} P_004C1318;
typedef struct B_004C1318 {
    s32 pad0;
    u8 *buf;
} B_004C1318;
typedef struct Type1 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    B_004C1318 *b;
    s32 pos;
    u8 pad44[0x50 - 0x44];
    P_004C1318 *p;
} Type1;
extern s32 ssl2_read(Type1 *, u8 *, s32);
extern s32 ssl2_partial_read(Type1 *, s32, s32);
extern void ssl2_send_error(Type1 *, s32);
extern s32 func_0011A2DC(void *, void *, s32);
/* Reads the SSLv2 server verify message and checks that it echoes the challenge. Returns 1, or
   -1 on error. */
s32 ssl2_get_server_verify(Type1 *ssl) {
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
    if (func_0011A2DC(buf, ssl->p->challenge, ssl->p->challenge_length)) {
        ssl2_send_error(ssl, 0);
        ERR_put_error(0x14, 0x6E, 0x88, 0, 0);
        return -1;
    }
    return 1;
}
