#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_006D50F0). */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Type2;
typedef struct {
    s8 f0;
    u8 pad1[11];
    s8 f8;
    u8 pad9[7];
    s8 f10;
    u8 pad11[3];
    s32 f14;
    s32 f18;
    s8 f1C;
    u8 pad1D[3];
    s32 f20;
    s32 f24;
    s32 f28;
    Type2 f2C;
    Type2 f38;
    s32 f44;
    s32 f48;
} Type3;
s32 func_L00_0077D148(s32, s32, s32, s32);
s32 func_L00_0077D0F0(s32, s32, s32, s32);
void func_0011A518(s32 *, s32, s32);

s32 func_L00_00770228(s32 arg0, s32 arg1, s32 arg2) {
    Type3 *p = (Type3 *)arg0;
    u32 r;
    u32 m;
    u32 rem;
    u32 a;
    u32 b;
    s32 n;
    Type2 *l;
    Type2 *l2;

    p->f0 = 0;
    p->f8 = 0;
    p->f10 = 0;
    p->f14 = 10000;
    p->f18 = -1;
    p->f1C = 0;
    p->f24 = p->f20 = -1;
    p->f28 = arg2;
    b = arg0 + 0x50;
    m = 4;
    rem = b % m;
    if (rem != 0) {
        b += m - rem;
    }
    r = b;
    n = func_L00_0077D148(r, arg2 * 2, 420, 4);
    p->f44 = func_L00_0077D0F0(r, n, 420, 4);
    r += n;
    rem = r % m;
    a = r;
    if (rem != 0) {
        a = r + (m - rem);
    }
    r = a;
    p->f48 = r;
    l = &p->f2C;
    l2 = &p->f38;
    func_0011A518((s32 *)r, 0, p->f28 * 8);
    l->f0 = 0;
    l->f8 = p->f48;
    l->f4 = 0;
    l2->f0 = 0;
    l2->f8 = p->f28 * 4 + p->f48;
    l2->f4 = 0;
    return arg0;
}
