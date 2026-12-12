/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
/* Ported from func_L39_004C1478 in OpenRAC rac3-decomp (src/levels/39_multiplayer_menu/L39_004C0E50.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
struct S_004C1318;
extern s32 func_L00_005010B0(struct S_004C1318 *, u8 *, s32);
extern s32 func_L00_00501D70(struct S_004C1318 *, s32, s32);
extern void func_L00_00501F00(struct S_004C1318 *, s32);
typedef struct P_004C1318 {
    u8 pad0[0x6C];
    s32 len;
    u8 data[1];
} P_004C1318;
typedef struct B_004C1318 {
    s32 pad0;
    u8 *buf;
} B_004C1318;
typedef struct S_004C1318 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    B_004C1318 *b;
    s32 pos;
    u8 pad44[0x50 - 0x44];
    P_004C1318 *p;
} S_004C1318;
extern s32 func_L00_005010B0(S_004C1318 *, u8 *, s32);
extern s32 func_L00_00501D70(S_004C1318 *, s32, s32);
extern void func_L00_00501F00(S_004C1318 *, s32);
extern s32 func_0011A2DC(void *, void *, s32);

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

s32 func_L00_004FD278(S_004C1478 *s) {
    u8 *buf = s->b->buf;
    s32 n;
    CB_004C1478 cb;

    if (s->state == 0x1070) {
        n = func_L00_005010B0((S_004C1318 *)s, buf + s->pos, 1 - s->pos);
        if (n < 1 - s->pos) {
            return func_L00_00501D70((S_004C1318 *)s, 0x6C, n);
        }
        s->pos = n;
        if (buf[0] == 7) {
            s->state = 0x1091;
            if (s->cb != 0) {
                cb = s->cb;
            } else {
                cb = s->d->cb;
            }
            if (cb) {
                cb(s, 0x1001, 1);
            }
            s->state = 0x1050;
            return 1;
        }
        if (buf[0] != 6) {
            if (buf[0] != 0) {
                func_L00_00501F00((S_004C1318 *)s, 0);
                func_L00_004F84C8(0x14, 0x6C, 0xD4, 0, 0);
            } else {
                func_L00_004F84C8(0x14, 0x6C, 0xC8, 0, 0);
            }
            return -1;
        }
        s->pos = 0;
        s->state = 3;
    }
    n = func_L00_005010B0((S_004C1318 *)s, buf + s->pos, 16 - s->pos);
    if (n < 16 - s->pos) {
        return func_L00_00501D70((S_004C1318 *)s, 0x6C, n);
    }
    if (s->x5C != 0) {
        if (!(s->flags & 1)) {
            if (func_0011A2DC(buf, &((P_004C1478 *)s->p)->data, ((P_004C1478 *)s->p)->len)) {
                func_L00_00501F00((S_004C1318 *)s, 0);
                func_L00_004F84C8(0x14, 0x6C, 0xE7, 0, 0);
                return -1;
            }
        }
    } else {
        ((P_004C1478 *)s->p)->len = 16;
        ((P_004C1478 *)s->p)->data = *(V_004C1478 *)buf;
    }
    return 1;
}
