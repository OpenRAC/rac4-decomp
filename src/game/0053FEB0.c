/* cflags: */
/* C from the PAL source src/pal/game/005412B0.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern u8 D_001721E0[];
s32 D_00220E80 = 0;
f32 D_00220E84 = 0;
extern s32 *D_0021DE2C;
extern s32 D_0021DE40;

extern s32 func_005411A0(u8 *);
extern s32 func_005414D0(u8 *, f32 *, f32 *);
extern void func_00541C58(u8 *, s32, s32, s32);
extern void func_00541DF0(u8 *, s32, s32);
extern void func_00541D18(u8 *, s32, s32, s32);

void func_0053FEB0(u8 *o) {
    f32 f[2];
    s32 n;
    s32 ok;
    u8 *d;

    if (*(s32 *)(o + 0x18) == 0) {
        return;
    }
    if (*(void (**)(s32))(o + 0x20) != NULL) {
        (*(void (**)(s32))(o + 0x20))(*(s32 *)(o + 0x18));
    }
    if (o[0x2C] == 0 || *(s32 *)(o + 8) == 2) {
        return;
    }
    d = D_001721E0;
    if (D_00220E80 + 3000 >= *(s32 *)(d + 0x218)) {
        return;
    }
    if (*(s32 *)(o + 0x44) == -1) {
        *(s32 *)(o + 0x44) = func_005411A0(o);
    }
    ok = 1;
    if (*D_0021DE2C >= 3) {
        s32 t = ((*(s32 *)(o + 0x18) >> 8) ^ D_0021DE40) & 0xF;
        ok = t == 0;
    }
    if (!ok) {
        return;
    }
    if (*(s32 *)(o + 0x44) != *(s32 *)(d + 0x10)) {
        return;
    }
    if (*(s32 *)(o + 0x30) + 3000 >= *(s32 *)(d + 0x218) && *(s32 *)(o + 0x48) != -1) {
        return;
    }
    n = func_005414D0(o, &f[0], &f[1]);
    if (*(s32 *)(o + 0x48) == -1) {
        if (n != -1) {
            func_00541C58(o, n, o[0x51], d[0x10]);
            *(s32 *)(o + 0x4C) = -1;
            *(s32 *)(o + 0x48) = n;
            o[0x51]++;
            return;
        }
    } else if (n == -1) {
        func_00541DF0(o, o[0x51], d[0x10]);
        *(s32 *)(o + 0x48) = n;
        *(s32 *)(o + 0x4C) = n;
        o[0x51]++;
        return;
    }
    if (*(s32 *)(o + 0x48) == n || *(s32 *)(o + 0x48) == -1 || n == -1) {
        return;
    }
    if (f[1] > D_00220E84) {
        if (f[0] < D_00220E84 || f[0] < f[1] * 0.5f) {
            func_00541D18(o, n, o[0x51], D_001721E0[0x10]);
            *(s32 *)(o + 0x4C) = *(s32 *)(o + 0x48);
            *(s32 *)(o + 0x48) = n;
            o[0x51]++;
        }
    }
}
