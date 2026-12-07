/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    u8 *f0;
    u8 *f4;
    u8 *f8;
    s32 fC;
    s32 f10;
};

typedef struct Type3 Type3;
struct Type3 {
    Type1 f0;
    s32 f14;
    s32 f18;
    u8 *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
};

typedef struct Type2 Type2;
struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
};

extern s32 func_01EDB5C0(s32 ctx, u8 *buf, u8 *o);
extern s32 func_01EAA130(s32 mode, Type1 *c, u8 *buf, u32 n);
extern void *func_0011A41C(u8 *dst, u8 *src, s32 n);
extern s32 func_01ED5DD0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Encodes the 20-byte header of arg0 with func_01EDB5C0, writes the total length at +0x2C, places the header before any pending data and sends it with func_01ED5DD0. */
s32 func_01EDB798(Type3 *arg0, Type2 *arg1) {
    Type1 c;
    s32 n;
    s32 rest;
    u8 *p;
    s32 ret;

    if (arg0 == NULL) {
        return -0x15;
    }
    if (arg1 == NULL) {
        return -0x15;
    }
    c = arg0->f0;
    c.f8 = c.f0;
    ret = func_01EDB5C0(1, (u8 *)&c, (u8 *)arg0);
    if (ret != 0) {
        return ret;
    }
    rest = arg0->f0.f8 - arg0->f1C;
    n = c.f8 - c.f0;
    c.f8 = c.f0;
    arg0->f2C = rest + n + (arg0->f0.fC > 0);
    if (func_01EAA130(1, &c, (u8 *)&arg0->f2C, 4) == 0) {
        return -0xA;
    }
    if (rest != 0) {
        p = arg0->f1C - n;
        func_0011A41C(p, c.f0, n);
    } else {
        p = arg0->f0.f0;
    }
    if (func_01ED5DD0(arg1->f8, arg1->fC, arg0->f2C, (s32)p) != 0) {
        return -5;
    }
    return 0;
}
