/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xA0];
    vu0_q row0;
    vu0_q row1;
} Obj;

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, s32 *acc) {
    vu0_q saved[1];

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), *acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v, s32 *acc) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), *acc), saved));
}

/* Splits the clamped offset from the object to pos into two tilt amounts along the object's axes. */
void carrier_get_tilt_toward(Obj *obj, s32 unused, vu0_q pos, f32 *side, f32 *front) {
    vu0_q v, way;
    s32 acc;

    way = vu0_to_quad(vu0_sub_xyz(obj->pos, pos));
    v = vu0_from_quad(way);
    if (length(v, &acc) > 0.08f) {
        v = vu0_resize_copy(vu0_from_quad(way), 0.08f);
    }
    *side = dot(v, obj->row1, &acc) * -2.5f;
    *front = dot(v, obj->row0, &acc) * 2.5f;
}
