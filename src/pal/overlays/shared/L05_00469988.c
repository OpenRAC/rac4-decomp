/* cflags: -ffast-math */
#include "common.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Type1 {
    u8 pad0[0xA8];
    u8 fA8[0x10];
} Type1;
extern Type1 D_00171DB8;
extern s32 D_00171E80[][10];
extern s32 D_00171EF8[][10];

extern void func_00476A38(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern f32 func_00454328(f32, f32);
extern void func_L01_00599B20(f32 *, f32, f32);

/* Smooth the two input axes and limit the vertical angle. */
u8 *func_L05_00469988(void *arg0, u8 *arg1, u8 *o, f32 *ang0, f32 *vel0, f32 *ang1, f32 *vel1)
{
    u8 *ctl;
    f32 k25, k21, k22, k24, k23, a, b, c;
    f32 x, y;
    f32 tmp;
    f32 r;
    s32 idx;
    s32 k;

    ctl = *(u8 **)(o + 0x2F00);
    k25 = 0.00698131742f;
    k21 = 0.0349065885f;
    k22 = 0.0279252697f;
    k24 = -0.52359879f;
    k23 = 1.04719758f;
    a = 0.00349065871f;
    b = 0.00279252697f;
    c = 0.174532935f;
    if (*(s16 *)(o + 0x3BA) != 0) {
        x = 0.0f;
        y = x;
    } else {
        y = -*(f32 *)(ctl + 0x100);
        x = *(f32 *)(ctl + 0x104);
        y -= *(f32 *)(ctl + 0x108);
        x += *(f32 *)(ctl + 0x10C);
        idx = *(s32 *)(o + 0x2F10);
        k = D_00171DB8.fA8[idx];
        y = MAX(MIN(y, 1.0f), -1.0f);
        x = MAX(MIN(x, 1.0f), -1.0f);
        if (D_00171E80[k][idx] != 0) {
            x = -x;
        }
        if (D_00171EF8[k][idx] != 0) {
            y = -y;
        }
    }
    tmp = y * c;
    if (tmp == 0.0f && __builtin_fabsf(*vel0) < b) {
        *vel0 = 0.0f;
    } else {
        func_00476A38(vel0, tmp, a, b, c);
    }
    *ang0 = func_00454328(*ang0, *vel0);
    tmp = x * k22;
    if (tmp > 0.0f) {
        func_L01_00599B20(&tmp, k23 - *(f32 *)(arg1 + 0x274), k21);
    } else {
        func_L01_00599B20(&tmp, k24 - *(f32 *)(arg1 + 0x274), k21);
    }
    if (tmp == 0.0f && __builtin_fabsf(*vel1) < k21) {
        *vel1 = 0.0f;
    } else {
        func_00476A38(vel1, tmp, k25, k21, k22);
    }
    r = func_00454328(*ang1, *vel1);
    *ang1 = MAX(k24, MIN(k23, r));
    return ctl;
}
