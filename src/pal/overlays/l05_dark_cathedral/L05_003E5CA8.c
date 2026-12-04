#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Slot {
    u8 pad0[0x3C];
    u8 *x3C;
} Slot;

extern Slot D_0023F400[];
extern f32 D_00222A8C;
extern s32 D_00222A20;
extern void func_00474368(u8 *, s32, s32);
extern u8 *func_004756A8__pal(u8 *, s32, s32);
extern s32 func_00472E40(s32);
extern u128 func_004FF0F0(u128, f32);
extern u128 func_L01_005A32E0(u8 *, u128, f32, f32, f32);
extern void func_L01_00555640(u8 *, u128, u128, f32, f32, f32, s32, s32, s32, s32, s32);
extern s16 func_004E2EF0(s32, s32, u8 *);

void func_L05_003E5CA8(u8 *moby) {
    u128 pos[1];
    u128 val;
    u8 *r;

    switch (moby[0x20]) {
    case 0:
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (moby[0x2C] == 0xFF || (&D_0023F400[0] + moby[0x2C])->x3C != moby) {
            r = 0;
        } else {
            r = func_004756A8__pal(moby, 0x0FFFFFFF, 0);
        }
        if (r != 0 && *(s16 *)(*(u8 **)(r + 0x20) + 0xBC) == 0x24E0) {
            moby[0x30] = 0x20;
            *(u16 *)(moby + 0x32) = 0x20;
            func_00474368(moby, 2, -1);
        }
        moby[0x2C] = 0xFF;
        break;
    case 2:
        if (D_00222A8C < 0.9f) {
            if (func_00472E40(10) == 0) {
                val = func_004FF0F0(*(u128 *)(moby + 0xE0), 0.16000001f);
                pos[0] = func_L01_005A32E0(moby, pos[0], 0.0f, 0.0f, *(f32 *)(moby + 0x70) * 5.2f);
                func_L01_00555640((u8 *)&D_00222A20, pos[0], val, 0.1f, 0.14000001f, 0.0f, 3, 2, 30, 0x50A0A0, 0);
                func_004E2EF0(0, 0, moby);
            }
        }
        break;
    }
}
