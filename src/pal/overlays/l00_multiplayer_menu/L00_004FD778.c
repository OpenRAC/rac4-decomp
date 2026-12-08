/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct Id16 {
    u8 b[16];
} Id16;
typedef struct Type2 {
    s32 pad0;
    u8 *data;
} Type2;
typedef struct Type3 {
    u8 pad0[0x44];
    s32 session_id_length;
    u8 session_id[16];
} Type3;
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
    Type3 *session;
    u8 padB4[0xC0 - 0xB4];
    void (*info_callback)(void *, s32, s32);
    u8 padC4[0xDC - 0xC4];
    Type4 *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long options;
} Type1;

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_005010B0(Type1 *, u8 *, s32);
extern s32 func_L00_00501D70(Type1 *, s64, s32);
extern void func_L00_00501F00(Type1 *, s32);
extern s32 func_0011A2DC();

/* In state 0x1070 reads a 1-byte type (7: info callback 0x1001, state 0x1050, return 1; 6: go on; else error -1), then reads 16 bytes and stores them as the session id, or compares them with it when hit is set and options bit 0 is clear. */
s32 func_L00_004FD778(Type1 *s) {
    u8 *buf = s->init_buf->data;
    void (*cb)(void *, s32, s32);
    s32 i;

    if (s->state == 0x1070) {
        i = func_L00_005010B0(s, buf + s->init_num, 1 - s->init_num);
        if (i < 1 - s->init_num) {
            return func_L00_00501D70(s, 0x6C, i);
        }
        s->init_num = i;
        if (buf[0] == 7) {
            s->state = 0x1091;
            if (s->info_callback != NULL) {
                cb = s->info_callback;
            } else {
                cb = s->ctx->info_callback;
            }
            if (cb != NULL) {
                cb(s, 0x1001, 1);
            }
            s->state = 0x1050;
            return 1;
        }
        if (buf[0] != 6) {
            if (buf[0] != 0) {
                func_L00_00501F00(s, 0);
                func_L00_004F84C8(0x14, 0x6C, 0xD4, 0, 0);
            } else {
                func_L00_004F84C8(0x14, 0x6C, 0xC8, 0, 0);
            }
            return -1;
        }
        s->init_num = 0;
        s->state = 3;
    }
    i = func_L00_005010B0(s, buf + s->init_num, 16 - s->init_num);
    if (i < 16 - s->init_num) {
        return func_L00_00501D70(s, 0x6C, i);
    }
    if (!s->hit) {
        s->session->session_id_length = 16;
        *(Id16 *)s->session->session_id = *(Id16 *)buf;
    } else if (!(s->options & 1)) {
        if (func_0011A2DC(buf, s->session->session_id, s->session->session_id_length)) {
            func_L00_00501F00(s, 0);
            func_L00_004F84C8(0x14, 0x6C, 0xE7, 0, 0);
            return -1;
        }
    }
    return 1;
}
