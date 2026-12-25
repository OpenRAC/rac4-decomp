#include "common.h"
#include "names/core.h"

extern void libc_assert_fail(void *, s32, void *);
extern u8 D_003D2FB0[];
extern u8 D_002208E0[];

// Fill four weights from t: t, t / 2, 1 - t and (1 - t) / 2. Reports an error
// through `libc_assert_fail` when the pointer is null.
void func_004EE718(s32 unused0, f32 *weights, f32 t) {
    f32 inverse;
    if (weights == NULL) libc_assert_fail(D_003D2FB0, 0x3D, D_002208E0);
    inverse = 1.0f - t;
    weights[0] = t;
    weights[2] = inverse;
    weights[1] = t * 0.5f;
    weights[3] = inverse * 0.5f;
}
