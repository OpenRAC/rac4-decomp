#include "common.h"

extern s32 D_0021DE40;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern u8 *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern s32 func_L01_004A8B18(void *, s32, ...);
extern void func_0045DFC8(s16, s16, s16, void *, f32, f32, f32, f32);

void func_L01_004A8FB0(u8 *arg0, s32 arg1) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = func_0047DE20();
    s16 id;

    if (vars[0x679] != *(s32 *)(state + 0x30)) {
        return;
    }
    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (D_0021DE40 - *(s32 *)(state + 0x40) < 6000) {
        return;
    }
    if (D_0024AE20[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (func_00472E40(8) != 0) {
        return;
    }
    id = -1;
    if (vars[0x679] == 1 && arg1 != 0) {
        id = func_L01_004A8B18(vars + 0x693, 2, 0x2A58, 0x2A59);
    } else if (vars[0x679] == 2 && arg1 != 0) {
        id = 0x2A5A;
    } else if (vars[0x679] == 1 && arg1 == 0) {
        id = func_L01_004A8B18(vars + 0x693, 2, 0x2A5B, 0x2A5C);
    } else if (vars[0x679] == 2 && arg1 == 0) {
        id = func_L01_004A8B18(vars + 0x693, 2, 0x2A5D, 0x2A5E);
    }
    if (id < 0) {
        return;
    }
    *(s32 *)(state + 0x18) = D_0021DE40;
    *(s32 *)(state + 0x40) = D_0021DE40;
    *(s32 *)(vars + 0x6D4) = id;
    *(s32 *)(state + 0x30) = func_00472E70(1, 2);
    func_0045DFC8(id, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
}
