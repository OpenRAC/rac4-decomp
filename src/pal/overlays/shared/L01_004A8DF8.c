#include "common.h"

extern s32 D_0021DE40;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern u8 *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern void func_0045E168(s32, s32, s32);
extern void func_0045DFC8(s16, s16, s16, void *, f32, f32, f32, f32);

void func_L01_004A8DF8(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *state = func_0047DE20();
    s32 *p;
    u8 *obj;
    s16 t;
    s16 id;
    u8 kind;

    if (vars[0x688] != 0) {
        return;
    }
    if (arg0[0x20] == 0x18 || arg0[0x69] == 5) {
        return;
    }
    p = *(s32 **)(vars + 0x6BC);
    if (p == 0) {
        return;
    }
    obj = (u8 *)p[1];
    if (obj == 0) {
        return;
    }
    if (p[0] != 4) {
        return;
    }
    if (*(s16 *)(obj + 0xBC) == 0x2408 && D_0024AE20[0] != 1 && D_0024AE4C[0] <= 0) {
        func_0045E168(0x32F8, 0x743, 2);
    }
    if (D_0021DE40 - *(s32 *)(state + 0x3C) < 6000) {
        return;
    }
    if (D_0024AE20[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (func_00472E40(4) != 0) {
        return;
    }
    kind = vars[0x679];
    id = -1;
    if (kind == 1) {
        t = *(s16 *)(*(u8 **)(*(u8 **)(vars + 0x6BC) + 4) + 0xBC);
        if (t == 0x202A || t == 0x20BF || t == 0x2408) {
            id = 0x2A4E;
        } else if (t == 0x2722) {
            id = 0x2A4F;
        }
    } else if (kind == 2) {
        id = 0x2A4A;
    }
    if (id >= 0) {
        *(s32 *)(state + 0x18) = D_0021DE40;
        *(s32 *)(state + 0x3C) = D_0021DE40;
        *(s32 *)(vars + 0x6D4) = id;
        func_0045DFC8(id, -1, 3, arg0, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
