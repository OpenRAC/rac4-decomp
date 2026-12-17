/* cflags: -ffast-math */
#include "common.h"

typedef struct Type1 {
    u8 pad0[0xA8];
    u8 fA8[0x10];
} Type1;

extern Type1 D_00171D38;
extern s32 D_00171E00[][10];
extern s32 D_00171E78[][10];

extern void func_00476158(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern f32 func_00453B10(f32, f32);
extern void func_L01_00595840(f32 *, f32, f32);

u8 *func_L05_00468760(void *arg0, u8 *arg1, u8 *o, f32 *ang0, f32 *vel0, f32 *ang1, f32 *vel1) {
    u8 *ctl;
    f32 k24 = -0.5235987901687622f;
    f32 k23 = 1.0471975803375244f;
    f32 x, y;
    f32 tmp;
    f32 c = 0.1454441100358963f;
    f32 k22 = 0.02327105775475502f;
    f32 r;
    s32 idx;
    s32 k;

    ctl = *(u8 **)(o + 0x2F00);
    if (*(s16 *)(o + 0x3BA) != 0) {
        x = 0.0f;
        y = x;
    } else {
        y = -*(f32 *)(ctl + 0x100);
        x = *(f32 *)(ctl + 0x104);
        y -= *(f32 *)(ctl + 0x108);
        x += *(f32 *)(ctl + 0x10C);
        idx = *(s32 *)(o + 0x2F10);
        k = D_00171D38.fA8[idx];
        y = y < 1.0f ? y : 1.0f;
        y = y > -1.0f ? y : -1.0f;
        x = x < 1.0f ? x : 1.0f;
        x = x > -1.0f ? x : -1.0f;
        if (D_00171E00[k][idx] != 0) {
            x = -x;
        }
        if (D_00171E78[k][idx] != 0) {
            y = -y;
        }
    }
    tmp = y * c;
    if (tmp == 0.0f && __builtin_fabsf(*vel0) < 0.0019392548128962517f) {
        *vel0 = 0.0f;
    } else {
        func_00476158(vel0, tmp, 0.0024240685161203146f, 0.0019392548128962517f, c);
    }
    *ang0 = func_00453B10(*ang0, *vel0);
    tmp = x * k22;
    if (tmp > 0.0f) {
        func_L01_00595840(&tmp, k23 - *(f32 *)(arg1 + 0x274), 0.024240685626864433f);
    } else {
        func_L01_00595840(&tmp, k24 - *(f32 *)(arg1 + 0x274), 0.024240685626864433f);
    }
    if (tmp == 0.0f && __builtin_fabsf(*vel1) < 0.024240685626864433f) {
        *vel1 = 0.0f;
    } else {
        func_00476158(vel1, tmp, 0.004848137032240629f, 0.024240685626864433f, k22);
    }
    r = func_00453B10(*ang1, *vel1);
    r = k23 < r ? k23 : r;
    r = k24 > r ? k24 : r;
    *ang1 = r;
    return ctl;
}
