#include "common.h"

extern s32 D_0021DE40;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern u8 *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern s32 func_L01_004A8B18(void *, s32, ...);
extern void func_0045DFC8(s16, s16, s16, void *, f32, f32, f32, f32);

void func_L01_004A9188(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = func_0047DE20();
    s16 id;
    u8 kind;

    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (D_0021DE40 - *(s32 *)(state + 0x44) < 6000) {
        return;
    }
    if (D_0024AE20[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (func_00472E40(8) != 0) {
        return;
    }
    kind = vars[0x679];
    id = -1;
    if (kind == 1) {
        id = func_L01_004A8B18(vars + 0x694, 2, 0x2A8B, 0x2A8C);
    } else if (kind == 2) {
        id = func_L01_004A8B18(vars + 0x694, 1, 0x2A90);
    }
    if (id >= 0) {
        *(s32 *)(state + 0x18) = D_0021DE40;
        *(s32 *)(vars + 0x6D4) = id;
        *(s32 *)(state + 0x44) = D_0021DE40;
        func_0045DFC8(id, -1, 3, arg0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
}
