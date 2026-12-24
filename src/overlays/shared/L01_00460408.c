/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0xB8];
    f32 angle;
} Obj;

extern f32 func_004539F0(f32, f32);
extern f32 func_00453BF8(f32, f32);

/* Keeps the division a division. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Shortens a vector to at most 70 percent, the more it points away from the object's angle. */
void func_L01_00460408(Obj *obj, vu0_q *v) {
    f32 turn = func_00453BF8(obj->angle, func_004539F0(vec_x(*v), vec_y(*v)));
    f32 len;

    turn = turn < 1.8325957f ? turn : 1.8325957f;
    len = length(*v);
    *v = vu0_resize_copy(*v, len * (ratio(1.8325957f - turn, 1.8325957f) * 0.3f + 0.7f));
}
