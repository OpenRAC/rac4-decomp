#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern void libc_assert_fail(void *, s32, void *);
extern u8 str_behaviors_cpp[];
extern u8 blend_weights_assert_expression[];

// Fill four weights from t: t, t / 2, 1 - t and (1 - t) / 2. Reports an error
// through `libc_assert_fail` when the pointer is null.
void math_fill_blend_weights(s32 unused0, f32 *weights, f32 t) {
    f32 inverse;
    if (weights == NULL) libc_assert_fail(str_behaviors_cpp, 0x3D, blend_weights_assert_expression);
    inverse = 1.0f - t;
    weights[0] = t;
    weights[2] = inverse;
    weights[1] = t * 0.5f;
    weights[3] = inverse * 0.5f;
}
