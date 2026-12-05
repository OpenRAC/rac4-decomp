/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C91C0). */
typedef struct Type2 {
    u8 pad0[0xE4];
    s32 fE4;
} Type2;

typedef struct Type3 Type3;
typedef void (*Cb_004C91C0)(Type3 *, s32, s32);

typedef struct Type4 {
    u8 pad0[0x88];
    Cb_004C91C0 f88;
    s32 f8C;
} Type4;

struct Type3 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    s32 (*f20)(Type3 *);
    u8 pad24[0x54 - 0x24];
    Type2 *f54;
    u8 pad58[0xCC - 0x58];
    Cb_004C91C0 fCC;
    s32 fD0;
    u8 padD4[0xDC - 0xD4];
    Type4 *fDC;
    u8 padE0[0x110 - 0xE0];
    u32 f110;
};

extern s32 func_L00_00500CE0(Type3 *);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_00505168(Type3 *, s32, s32, s32);
extern void func_L00_004FE1F8(Type3 *, s32, s32);

s32 func_L00_00504FC0(Type3 *s, s32 type, s32 buf, s32 len)
{
    Cb_004C91C0 cb = 0;
    s32 cbarg = 0;
    s32 done;
    s32 r;
    s32 p;

    s->f18 = 1;
    done = s->f54->fE4;
    s->f54->fE4 = 0;
    if ((func_L00_00500CE0(s) & 0x3000) && s->f1C == 0) {
        if (s->f20 == 0) {
            func_L00_004F84C8(0x14, 0x9F, 0x44D, 0, 0);
            return -1;
        }
        r = s->f20(s);
        if (r < 0) {
            return r;
        }
        if (r == 0) {
            func_L00_004F84C8(0x14, 0x9F, 0xE5, 0, 0);
            return -1;
        }
    }
    len -= done;
    for (;;) {
        p = buf + done;
        r = func_L00_00505168(s, type, p, s->f110 < len ? s->f110 : len);
        if (s->f1C == 0) {
            if (s->fCC != 0) {
                cb = s->fCC;
                cbarg = s->fD0;
            } else if (s->fDC->f88 != 0) {
                cbarg = s->fDC->f8C;
                cb = s->fDC->f88;
            }
            if (cb != 0) {
                cb(s, 8, cbarg);
            }
        }
        if (r <= 0) {
            s->f54->fE4 = done;
            return r;
        }
        if (type == 0x16) {
            func_L00_004FE1F8(s, p, r);
        }
        if (r == len) {
            return done + r;
        }
        len -= r;
        done += r;
    }
}
