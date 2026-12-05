/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void *func_0011A518(void *, s32, s32);
extern int func_00126BA0();
extern s32 func_01E9DCF0(s32 a0, s32 a1);
extern s32 func_01E9DD18(void *p);
extern s32 func_01E9DD40(s32 a0, s32 a1, s32 a2);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type1;

typedef struct {
    s32 f0;
    char pad4[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u32 f28;
    u32 f2C;
    s32 *f30;
    char pad34[0x10];
    void *f44;
    void *f48;
} Type2;

/* Allocates and initializes a 0x4C-byte record with a 0x20000000-aliased buffer. */
s32 func_01E9B0F0(s32 *arg0, Type2 **arg1)
{
    Type2 *p = 0;
    Type1 loc;
    u32 w;
    s32 n;
    s32 m;

    if (func_01E9DCF0((s32)&p, 0x4C) != 0) {
        return -1;
    }
    func_0011A518(p, 0, 0x4C);
    if (func_01E9DD40((s32)p + 0x44, *arg0, 0x40) != 0) {
        func_01E9DD18(&p);
        return -1;
    }
    func_0011A518(p->f48, 0, *arg0);
    m = *arg0;
    w = arg0[1] | 0x20000000;
    p->f24 = m;
    n = *arg0;
    p->f28 = (u32)p->f48 | 0x20000000;
    p->f2C = ((u32)p->f48 | 0x20000000) + n;
    p->f30 = (s32 *)w;
    p->f30[0] = 0;
    p->f30[4] = 0;
    p->f1C = p->f28;
    p->f20 = p->f28;
    func_0011A518(&loc, 0, 0x18);
    loc.f8 = 1;
    loc.f4 = 1;
    p->f0 = func_00126BA0(&loc);
    *arg1 = p;
    return 0;
}
