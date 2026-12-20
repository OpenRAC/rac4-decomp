#include "common.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

extern Target D_002423C0[];

extern void func_L00_0061E6E0(u8 *, s32, s32);
extern s32 func_00483340(u8 *);
extern s32 func_L01_005A01A8(f32 *, s32, s32, f32);
extern s32 func_00472590(s32, s32);
extern u8 *func_00474DD0(u8 *, s32, s32);
extern s32 func_00480FB8(void *, s32, s32 (*)(void *, s32), s32, s32, s32, f32);
extern s32 func_L01_00456D08(void *, s32);

/* Updates the object timer, handles a pending hit and clears the target index. */
s32 func_L01_004569E8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    u8 c;
    s32 n;

    func_L00_0061E6E0(moby, 5, -1);
    if (func_00483340(moby) != 1 && moby[0x20] != 4) {
        if (moby[0x23] < 0x78) {
            moby[0x23] = moby[0x23] + 5.0f;
        } else {
            n = func_L01_005A01A8((f32 *)(vars + 0x2A0), 0x78, 0xAA, 0.10471976548433304f) + func_00472590(-9, 9);
            moby[0x23] = n;
            c = moby[0x23] > 0xAA ? 0xAA : moby[0x23];
            moby[0x23] = c < 0x78 ? 0x78 : c;
        }
    } else if (moby[0x23] >= 7) {
        moby[0x23] = moby[0x23] - 5.0f;
    } else {
        moby[0x23] = 0;
    }
    if (moby[0x2C] == 0xFF || (&D_002423C0[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = func_00474DD0(moby, 0x800, 0);
    }
    if (hit != NULL && *(s32 *)(vars + 0x29C) != 0 && func_00483340(moby) == 0 && moby[0x20] != 4 &&
        (*(u16 *)(moby + 0x34) & 0x4000)) {
        func_00480FB8(moby, 1, func_L01_00456D08, 1, 0, 0, 0.0f);
    }
    moby[0x2C] = 0xFF;
    return 1;
}
