#include "common.h"

extern s32 D_00222C28;
extern u8 *D_00222E2C;
extern u8 *D_00222EA0;

extern void func_L01_0055B9C8(void *, u8 *, u8 *, s32);
extern s32 func_00454480(s32, s32, f32);
extern void func_L01_0055B2B0(void *, u8 *, s32, s32, s32);
extern void func_00452EC0(void *, u8 *, s32, u8 *);
extern void func_00452F08(void *, u8 *, s32, s32);
extern void func_L01_0055B718(void *, u8 *, s32);
extern void func_00474368(u8 *, s32, s32);

s32 func_L01_004340D0(u8 *moby, u8 *p, s32 arg2) {
    u8 *q = p + 0x40;
    s32 a;
    s32 b;

    *(s32 *)(p + 0xF0) = p[8];
    *(s32 *)(p + 0xF4) = p[9];
    *(s32 *)(p + 0xF8) = p[0xA];
    *(s32 *)(p + 0xFC) = p[0xB];
    func_L01_0055B9C8(&D_00222C28, q, p + 0x100, p[4]);
    a = *(s32 *)(p + 0x1C);
    b = func_00454480(a, 0, 0.25f);
    func_L01_0055B2B0(&D_00222C28, q, 0, b, a);
    func_L01_0055B2B0(&D_00222C28, q, 1, b, a);
    if (moby < D_00222E2C) {
        *(s16 *)p = (*(s16 *)p * 5 + 2) / 6;
        func_00452EC0(&D_00222C28, q, 0, moby + 0x10);
        if (*(s32 *)(p + 0xC) != -1) {
            func_00452EC0(&D_00222C28, q, 1, D_00222EA0 + *(s32 *)(p + 0xC) * 128 + 0x30);
        }
    }
    *(s32 *)(p + 0x10) = arg2;
    if (arg2 != 0) {
        func_00452F08(&D_00222C28, p + 0x40, arg2, 1);
    }
    if (p[5] != 0) {
        moby[0xBE] |= 4;
        func_00474368(moby, 1, -1);
    } else {
        func_L01_0055B718(&D_00222C28, p + 0x40, 1);
        moby[0xBE] &= ~4;
        func_00474368(moby, 2, -1);
    }
    return 1;
}
