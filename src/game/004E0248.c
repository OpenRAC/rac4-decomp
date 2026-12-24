/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
extern vu0_q D_00229BC0;
typedef struct { s32 pad0; f32 *info; } Slot;
extern s32 func_004E0148(const void *, s32, f32, f32, f32);

static __inline__ f32 sqrt_len(vu0_q *saved, vu0_q *second, vu0_q sum) {
    vu0_q root;
    __asm__("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(*saved) : "j"(sum));
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    *second = root;
    return vu0_read_x(root);
}

/* Volume of a slot's sound as heard at listener from position. */
s32 func_004E0248(Slot *slot, vu0_q *position, vu0_q *listener, s32 f) {
    union { vu0_q v; f32 f[4]; } saved, second;
    vu0_q d;
    f32 len;
    if (listener == 0) listener = &D_00229BC0;
    d = vu0_sub_xyz(*position, *listener);
    len = sqrt_len(&saved.v, &second.v, vu0_dot_xyz(d, d));
    return func_004E0148(slot->info, f, len, slot->info[0], slot->info[1]);
}
