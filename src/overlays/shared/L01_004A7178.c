#include "common.h"

extern s32 D_0021DDB8;
extern s32 D_0024AD20[];
extern s16 D_0024AD4C[];
extern u8 *func_0047D4E8(void);
extern s32 func_00472560(s32);
extern s32 func_L01_004A70D8(void *, s32, ...);
extern void func_0045D7B0(s16, s16, s16, void *, f32, f32, f32, f32);

void func_L01_004A7178(u8 *arg0, s32 arg1) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = func_0047D4E8();
    s16 id;
    u8 kind;

    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (D_0021DDB8 - *(s32 *)(state + 0x38) < 7200) {
        return;
    }
    if (D_0024AD20[0] == 1 || D_0024AD4C[0] > 0) {
        return;
    }
    if (func_00472560(8) != 0) {
        return;
    }
    kind = vars[0x679];
    id = -1;
    if (kind == 1) {
        switch (arg1) {
        case 5:
            id = func_L01_004A70D8(vars + 0x691, 2, 0x2A39, 0x2A3A);
            break;
        case 2:
            id = func_L01_004A70D8(vars + 0x691, 2, 0x2A3C, 0x2A3D);
            break;
        case 6:
            id = func_L01_004A70D8(vars + 0x691, 2, 0x2A41, 0x2A42);
            break;
        case 7:
            id = func_L01_004A70D8(vars + 0x691, 2, 0x2A44, 0x2A45);
            break;
        }
    } else if (kind == 2) {
        switch (arg1) {
        case 5:
            id = func_L01_004A70D8(vars + 0x691, 2, 0x335D, 0x2A3B);
            break;
        case 2:
            id = func_L01_004A70D8(vars + 0x691, 2, 0x2A3E, 0x2A3F, 0x2A40);
            break;
        case 6:
            id = func_L01_004A70D8(vars + 0x691, 2, 0x335E, 0x2A43);
            break;
        case 7:
            id = func_L01_004A70D8(vars + 0x691, 2, 0x335F, 0x2A46);
            break;
        }
    }
    if (id >= 0) {
        *(s32 *)(state + 0x18) = D_0021DDB8;
        *(s32 *)(state + 0x38) = D_0021DDB8;
        *(s32 *)(vars + 0x6D4) = id;
        func_0045D7B0(id, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
