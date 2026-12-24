/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 pad0[7];
    s32 f1C;
    vu0_q f20;
} Type1;

extern vu0_q D_00229BC0;
extern vu0_q func_004FE080(vu0_q, f32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);

static __inline__ f32 distance_squared(vu0_q *saved, vu0_q a, vu0_q b) {
    vu0_q d = vu0_sub_xyz(a, b);
    *saved = vu0_sum_scheduled_xyz(vu0_square(d), vu0_ones());
    return vu0_read_x(*saved);
}

/* Tests whether a sound is blocked: traces from the given point towards it, pulled in toward the listener. */
s32 func_004E0058(Type1 *sound, vu0_q *from, vu0_q *listener) {
    vu0_q saved[1];
    vu0_q target;
    vu0_q offset;

    if (listener == NULL) {
        listener = &D_00229BC0;
    }
    target = vu0_sub_xyz(sound->f20, *listener);
    target = vu0_scale_xyz(target, vu0_const_x(0x3F400000));
    offset = func_004FE080(target, 64.0f);
    target = offset;
    target = vu0_add_xyz(offset, *listener);
    if (900.0f < distance_squared(&saved[0], *from, target)) {
        return 0;
    }
    return func_00441088(from, &target, 0x82, sound->f1C, 0);
}
