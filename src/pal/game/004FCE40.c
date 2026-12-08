#include "common.h"

typedef struct {
    u8 pad0[0x2F24];
    f32 f2F24;
} Type1;

typedef struct {
    f32 f0;
    u8 pad4[0x14];
    f32 f18;
    u8 pad1C[0x8];
} Type2;

extern s32 func_0053F9D8(void);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472560(s32);
extern Type1 *D_003367B8[];
extern Type2 D_003DD4A8[];
extern s32 D_0021DFEC;
extern s32 D_0021DE98;
extern s32 D_0021F218;

/* Adds amount to an f32 accumulator; counts and subtracts steps of max f2F24 * rate * func_004725D8(1, 2). */
s32 func_004FCE40(s32 amount) {
    f32 max;
    f32 step;
    f32 v;
    f32 rate;
    s32 i;
    s32 count;
    Type1 **p;
    Type1 *x;

    if (func_0053F9D8() != 0) {
        return 0;
    }
    D_003DD4A8[0].f0 += (f32)amount;
    max = 0.0f;
    p = D_003367B8;
    x = *p;
    for (i = 0; i < 10; i++) {
        if (x != NULL) {
            v = x->f2F24;
            if (0.0f < v && max < v) {
                max = v;
            }
        }
        p++;
        x = *p;
    }
    count = 0;
    rate = D_003DD4A8[D_0021DFEC].f18;
    step = max * rate * func_004725D8(1.0f, 2.0f);
    if (D_0021DE98 == 15 && D_0021F218 == 3 && func_00472560(4) == 0) {
        step = 0.0f;
    }
    while (step < D_003DD4A8[0].f0) {
        D_003DD4A8[0].f0 -= step;
        count++;
        if (step <= 0.0f) {
            break;
        }
    }
    return count;
}
