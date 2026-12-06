/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C9F50). */
extern void func_L00_00507818(void *, void *);
extern s32 func_L00_00505E00(void *);

typedef struct Type2 {
    u8 pad0[0x50];
    s32 (*f50)(s32);
} Type2;

typedef struct Type3 {
    u8 pad0[0x54];
    Type2 *f54;
} Type3;

typedef struct Type4 {
    u8 pad0[0xA4];
    s32 fA4;
    u8 padA8[0x10C - 0xA8];
    s32 f10C;
    u8 f110;
    u8 f111;
} Type4;

typedef struct Type5 {
    u8 pad0[8];
    Type3 *f8;
    u8 padC[0x54 - 0xC];
    Type4 *f54;
    u8 pad58[0xB0 - 0x58];
    void *fB0;
    u8 padB4[0xDC - 0xB4];
    void *fDC;
} Type5;

s32 func_L00_00505D50(void *a, s32 arg1, s32 arg2) {
    Type5 *arg0 = a;
    s32 r = arg0->f8->f54->f50(arg2);
    if (r < 0) {
        return 1;
    }
    if (arg1 == 2 && arg0->fB0 != 0) {
        func_L00_00507818(arg0->fDC, arg0->fB0);
    }
    arg0->f54->f10C = 1;
    arg0->f54->f110 = arg1;
    arg0->f54->f111 = r;
    if (arg0->f54->fA4 == 0) {
        return func_L00_00505E00(arg0);
    }
    return -1;
}
