#include "common.h"

extern s32 D_0021E8A4;

typedef struct Ov { u8 pad[0x50]; s32 x50[6]; f32 x68[4]; } Ov;

s32 func_L01_004EF6D8(u8 *arg0, s32 arg1, u8 *arg2) {
    u8 *vars;
    u8 *other;
    u8 *ov;
    u8 *e;
    s32 i;
    s8 k;
    f32 f;
    f32 lim;
    s32 far;

    if (D_0021E8A4 != 1) {
        return 0;
    }
    vars = *(u8 **)(arg0 + 0xAC);
    other = *(u8 **)(vars + 0x2F4);
    if (other == NULL) {
        return 0;
    }
    ov = *(u8 **)(other + 0xAC);
    for (i = 0; i < 4; i++) {
        if (arg1 == *(s32 *)(ov + 0xD0 + i * 4)) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    far = *(f32 *)(ov + 0x278 + i * 16) + 0.5f < *(f32 *)(arg2 + 0xA8);
    if ((u8)far) {
        return 0;
    }
    if ((*(u8 **)(vars + 0x2F4))[0x20] == 3) {
        lim = 0.020000001f;
        if (*(f32 *)(*(u8 **)(vars + 0x2E0) + 0x258) < lim) {
            return 1;
        }
        return 0;
    }
    k = (ov + i)[0x2C4];
    if (k == -1) {
        return 0;
    }
    if (((Ov *)ov)->x50[k] != i) {
        return 0;
    }
    lim = 0.020000001f;
    if (((Ov *)ov)->x68[k] < lim) {
        return 1;
    }
    return 0;
}
