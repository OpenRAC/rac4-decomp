#include "common.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

extern Target D_002424C0[];
extern s32 D_00223EE0;
extern s32 D_0021DE40;

extern void func_L01_00510C28(void);
extern void func_L00_0061E5D0(u8 *, s32, s32);
extern u8 *func_004756A8__pal(u8 *, s32, s32);
extern s32 func_00453CE8(void *);
extern s32 func_004E2F98(s32, s32, u8 *, s32);
extern void func_00474368(u8 *, s32, s32);
extern s32 func_00472E40(s32);
extern void func_00470990(u8 *, s32, s32, s32);

s32 func_L01_005102E0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    s32 n;

    if (D_00223EE0 != D_0021DE40) {
        func_L01_00510C28();
        D_00223EE0 = D_0021DE40;
    }
    if (moby[0x2C] == 0xFF || (&D_002424C0[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = func_004756A8__pal(moby, 0x800, 0);
    }
    func_L00_0061E5D0(moby, 7, -1);
    func_00453CE8(vars + 0x4A0);
    if (hit != NULL && moby[0x20] != 0 && moby[0x20] != 4) {
        if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x2106) {
            *(f32 *)(hit + 0x2C) *= 0.5f;
        }
        if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x20AB || *(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x20E3) {
            *(f32 *)(hit + 0x2C) *= 0.5f;
        }
        if (*(s32 *)(vars + 0x4A0) == 0) {
            *(f32 *)(vars + 0x280) -= *(f32 *)(hit + 0x2C);
            *(s32 *)(vars + 0x4A0) = 5;
            func_004E2F98(6, 0, moby, 0x2510);
            *(s32 *)(vars + 0x49C) = 0x25;
        }
        if (*(f32 *)(vars + 0x280) < 0.0f) {
            goto die;
        }
    }
    moby[0x2C] = 0xFF;
    func_00453CE8(vars + 0x49C);
    n = *(s32 *)(vars + 0x49C);
    if (n >= 2) {
        *(u16 *)(moby + 0x34) |= 0x200;
        moby[0x23] = func_00472E40(0x80);
        *(u16 *)(moby + 0x34) |= 0x800;
        func_00470990(moby, 0, 0, 0xFF);
    } else if (n == 1) {
        moby[0x23] = 0x80;
        *(u16 *)(moby + 0x34) &= ~0xA00;
        func_00470990(moby, vars[0x464], vars[0x465], vars[0x466]);
    }
    if (*(u8 **)(moby + 0xB8) == NULL) {
        return 0;
    }
    if (*(s32 *)(*(u8 **)(*(u8 **)(moby + 0xB8) + 0xAC) + 0x6A8) == 0 || moby[0x20] == 4 || moby[0x20] == 0) {
        return 0;
    }
die:
    func_00474368(moby, 4, -1);
    return 0;
}
