#include "common.h"

extern s32 D_0021DDB8;
extern s32 D_0024AD20[];
extern s16 D_0024AD4C[];
extern u8 *func_0047D4E8(void);
extern s32 func_00472560(s32);
extern s32 func_L01_004A70D8(void *, s32, ...);
extern void func_0045D7B0(s16, s16, s16, void *, f32, f32, f32, f32);

void func_L01_004A7C30(u8 *arg0, s32 arg1) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = func_0047D4E8();
    s16 id;

    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (D_0021DDB8 - *(s32 *)(state + 0x4C) < 3600) {
        return;
    }
    if (D_0024AD20[0] == 1 || D_0024AD4C[0] > 0) {
        return;
    }
    if (func_00472560(4) != 0) {
        return;
    }
    id = -1;
    switch (arg1) {
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        if (vars[0x679] == 1) {
            id = func_L01_004A70D8(vars + 0x696, 2, 0x2A91, 0x2A92);
        } else if (vars[0x679] == 2) {
            id = func_L01_004A70D8(vars + 0x696, 1, 0x2A93);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }
    if (id >= 0) {
        *(s32 *)(state + 0x18) = D_0021DDB8;
        *(s32 *)(vars + 0x6D4) = id;
        *(s32 *)(state + 0x4C) = D_0021DDB8;
        func_0045D7B0(id, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
