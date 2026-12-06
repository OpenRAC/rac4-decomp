/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C59D8). */
typedef struct Type2 {
    u8 pad0[0x10];
    s32 f10;
} Type2;

typedef struct Type3 Type3;
typedef void (*Cb_004C59D8)(Type3 *, s32, s32);

typedef struct Type4 {
    u8 pad0[0x88];
    Cb_004C59D8 f88;
    s32 f8C;
} Type4;

struct Type3 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    s32 (*f20)(Type3 *);
    u8 pad24[0x50 - 0x24];
    Type2 *f50;
    u8 pad54[0xCC - 0x54];
    Cb_004C59D8 fCC;
    s32 fD0;
    s32 fD4;
    u8 padD8[0xDC - 0xD8];
    Type4 *fDC;
};

extern s32 func_L00_00500CE0(Type3 *);
extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void func_L00_00501F20(Type3 *);
extern s32 *func_0011A1A0(void);
extern s32 func_L00_00501A88(Type3 *, s32, s32);

s32 func_L00_005017D8(Type3 *s, s32 buf, s32 len)
{
    Cb_004C59D8 cb = 0;
    s32 cbarg = 0;
    s32 done;
    s32 r;

    if ((func_L00_00500CE0(s) & 0x3000) && s->f1C == 0) {
        if (s->f20 == 0) {
            func_L00_004F84C8(0x14, 0x7F, 0x44D, 0, 0);
            return -1;
        }
        r = s->f20(s);
        if (r < 0) {
            return r;
        }
        if (r == 0) {
            func_L00_004F84C8(0x14, 0x7F, 0xE5, 0, 0);
            return -1;
        }
    }
    if (s->fD4 != 0) {
        func_L00_00501F20(s);
        if (s->fD4 != 0) {
            return -1;
        }
    }
    *func_0011A1A0() = 0;
    s->f18 = 1;
    if (len <= 0) {
        return len;
    }
    done = s->f50->f10;
    s->f50->f10 = 0;
    len -= done;
    for (;;) {
        r = func_L00_00501A88(s, buf + done, len);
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
            s->f50->f10 = done;
            return r;
        }
        if (r == len) {
            return done + r;
        }
        len -= r;
        done += r;
    }
}
