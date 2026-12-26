/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct Id16 {
    u8 b[16];
} Id16;
typedef struct Type2 {
    s32 pad0;
    u8 *data;
} Type2;
typedef struct Ssl2State {
    u8 pad0[0x44];
    s32 session_id_length;
    u8 session_id[16];
} Ssl2State;
typedef struct Type4 {
    u8 pad0[0x7C];
    void (*info_callback)(void *, s32, s32);
} Type4;
typedef struct Type1 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type2 *init_buf;
    s32 init_num;
    u8 pad44[0x5C - 0x44];
    s32 hit;
    u8 pad60[0xB0 - 0x60];
    Ssl2State *session;
    u8 padB4[0xC0 - 0xB4];
    void (*info_callback)(void *, s32, s32);
    u8 padC4[0xDC - 0xC4];
    Type4 *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long options;
} Type1;

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl2_read(Type1 *, u8 *, s32);
extern s32 ssl2_partial_read(Type1 *, s64, s32);
extern void ssl2_send_error_ntsc(Type1 *, s32);
extern s32 libc_memcmp();

/* In state 0x1070 reads a 1-byte type (7: info callback 0x1001, state 0x1050, return 1; 6: go on; else error -1), then reads 16 bytes and stores them as the session id, or compares them with it when hit is set and options bit 0 is clear. */
s32 ssl2_get_server_finished(Type1 *ssl) {
    u8 *buf = ssl->init_buf->data;
    void (*cb)(void *, s32, s32);
    s32 i;

    if (ssl->state == 0x1070) {
        i = ssl2_read(ssl, buf + ssl->init_num, 1 - ssl->init_num);
        if (i < 1 - ssl->init_num) {
            return ssl2_partial_read(ssl, 0x6C, i);
        }
        ssl->init_num = i;
        if (buf[0] == 7) {
            ssl->state = 0x1091;
            if (ssl->info_callback != NULL) {
                cb = ssl->info_callback;
            } else {
                cb = ssl->ctx->info_callback;
            }
            if (cb != NULL) {
                cb(ssl, 0x1001, 1);
            }
            ssl->state = 0x1050;
            return 1;
        }
        if (buf[0] != 6) {
            if (buf[0] != 0) {
                ssl2_send_error_ntsc(ssl, 0);
                ERR_put_error(0x14, 0x6C, 0xD4, 0, 0);
            } else {
                ERR_put_error(0x14, 0x6C, 0xC8, 0, 0);
            }
            return -1;
        }
        ssl->init_num = 0;
        ssl->state = 3;
    }
    i = ssl2_read(ssl, buf + ssl->init_num, 16 - ssl->init_num);
    if (i < 16 - ssl->init_num) {
        return ssl2_partial_read(ssl, 0x6C, i);
    }
    if (!ssl->hit) {
        ssl->session->session_id_length = 16;
        *(Id16 *)ssl->session->session_id = *(Id16 *)buf;
    } else if (!(ssl->options & 1)) {
        if (libc_memcmp(buf, ssl->session->session_id, ssl->session->session_id_length)) {
            ssl2_send_error_ntsc(ssl, 0);
            ERR_put_error(0x14, 0x6C, 0xE7, 0, 0);
            return -1;
        }
    }
    return 1;
}
