#include "common.h"

extern s32 D_0021DE40;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern u8 *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern s32 func_L01_004A8B18(void *, s32, ...);
extern void func_0045DFC8(s16, s16, s16, void *, f32, f32, f32, f32);

void func_L01_004A9D60(u8 *arg0, s32 arg1) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = func_0047DE20();
    s16 id;

    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    if (D_0024AE20[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (arg1 == 1) {
        if (D_0021DE40 - *(s32 *)(state + 0x5C) < 500) {
            return;
        }
        *(s32 *)(state + 0x5C) = D_0021DE40;
        if (func_00472E40(4) != 0) {
            return;
        }
    } else if (D_0021DE40 - *(s32 *)(state + 0x5C) < 50) {
        return;
    }
    id = -1;
    if (func_00472E40(2) != 0) {
        if (vars[0x679] == 1) {
            id = func_L01_004A8B18(vars + 0x690, 12, 0x29D2, 0x29D3, 0x29D4, 0x29D5, 0x29D6, 0x29DB,
                                   0x29E2, 0x29E3, 0x29E4, 0x29E5, 0x29E6, 0x29E8);
        } else if (vars[0x679] == 2) {
            id = func_L01_004A8B18(vars + 0x690, 11, 0x29BB, 0x29BC, 0x29BF, 0x29C0, 0x29C3, 0x29C4,
                                   0x29C5, 0x29C7, 0x29C9, 0x29CD, 0x29CF);
        }
    } else {
        switch (arg1) {
        case 2:
            if (vars[0x679] == 1) {
                id = func_L01_004A8B18(vars + 0x690, 5, 0x29EB, 0x29E8, 0x29E5, 0x29D2, 0x29DD);
            } else if (vars[0x679] == 2) {
                id = func_L01_004A8B18(vars + 0x690, 5, 0x29EA, 0x29BB, 0x29BC, 0x29BD, 0x29CF);
            }
            break;
        case 4:
            if (vars[0x679] == 1) {
                id = func_L01_004A8B18(vars + 0x690, 6, 0x29F2, 0x29F3, 0x29F5, 0x29F4, 0x29F6, 0x2AB1);
            } else if (vars[0x679] == 2) {
                id = func_L01_004A8B18(vars + 0x690, 9, 0x29F7, 0x29F8, 0x3353, 0x3354, 0x3355, 0x29BF,
                                       0x29C0, 0x29C3, 0x29E2);
            }
            break;
        case 10:
            if (vars[0x679] == 1) {
                id = func_L01_004A8B18(vars + 0x690, 5, 0x29F9, 0x29FA, 0x29E6, 0x29DB, 0x29D4);
            } else if (vars[0x679] == 2) {
                id = func_L01_004A8B18(vars + 0x690, 5, 0x29FB, 0x29FC, 0x29FD, 0x29BE, 0x29C5);
            }
            break;
        case 5:
            if (vars[0x679] == 1) {
                id = func_L01_004A8B18(vars + 0x690, 7, 0x29FE, 0x29FF, 0x2A00, 0x29D5, 0x29D3, 0x29E3,
                                       0x29E4);
            } else if (vars[0x679] == 2) {
                id = func_L01_004A8B18(vars + 0x690, 8, 0x3356, 0x2A01, 0x2A02, 0x29CD, 0x29C4, 0x29CC,
                                       0x29C9, 0x29C7);
            }
            break;
        case 1:
            if (vars[0x679] == 1) {
                id = func_L01_004A8B18(vars + 0x690, 8, 0x2A03, 0x2A04, 0x2A05, 0x2A06, 0x2A07, 0x2A08,
                                       0x29E0, 0x29E9);
            } else if (vars[0x679] == 2) {
                id = func_L01_004A8B18(vars + 0x690, 8, 0x2A0E, 0x2A09, 0x2A0D, 0x2A0A, 0x2A0B, 0x2A0C,
                                       0x29CD, 0x29BF);
            }
            break;
        case 6:
            if (vars[0x679] == 1) {
                id = func_L01_004A8B18(vars + 0x690, 4, 0x2A0F, 0x2A10, 0x29D6, 0x29D7);
            } else if (vars[0x679] == 2) {
                id = func_L01_004A8B18(vars + 0x690, 4, 0x2A11, 0x2A12, 0x2A13, 0x29C3);
            }
            break;
        case 12:
            if (vars[0x679] == 1) {
                id = func_L01_004A8B18(vars + 0x690, 3, 0x29E7, 0x29DE, 0x29DF);
            } else if (vars[0x679] == 2) {
                id = func_L01_004A8B18(vars + 0x690, 3, 0x2A15, 0x2A16, 0x29C8);
            }
            break;
        case 11:
            if (vars[0x679] == 1) {
                id = func_L01_004A8B18(vars + 0x690, 4, 0x29D4, 0x29D9, 0x29E2, 0x29E0);
            } else if (vars[0x679] == 2) {
                id = func_L01_004A8B18(vars + 0x690, 4, 0x29CC, 0x29C3, 0x29BC, 0x29BB);
            }
            break;
        case 3:
            if (vars[0x679] == 1) {
                id = func_L01_004A8B18(vars + 0x690, 2, 0x2A89, 0x2A8A);
            } else if (vars[0x679] == 2) {
                id = func_L01_004A8B18(vars + 0x690, 1, 0x2A8D);
            }
            break;
        }
    }
    if (id >= 0) {
        *(s32 *)(state + 0x18) = D_0021DE40;
        *(s32 *)(vars + 0x6D4) = id;
        *(s32 *)(state + 0x5C) = D_0021DE40;
        func_0045DFC8(id, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
