/* Not matching yet: BYTES 43/248 (14 words differ) (tools/try_func.py func_00477D18 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    vu0_q f40[4];
} Cylinder;

extern Cylinder *D_00221494;

static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Tells whether a place lies inside a cylinder and gives its place in the cylinder's own axes. */
s32 func_00477D18(vu0_q place, s32 index, vu0_q *out) {
    Cylinder *cylinder;
    vu0_q local;
    f32 length;
    f32 z;

    if (index < 0) {
        return 0;
    }
    cylinder = &D_00221494[index];
    local = vu0_turn(vu0_set_w(vu0_sub_xyz(place, cylinder->f30), vu0_w_bits(0)), cylinder->f40);
    if (out != NULL) {
        *out = vu0_to_quad(local);
    }
    length = flat_length(local);
    z = vec_z(local);
    return length < 1.0f && z >= -1.0f && z <= 1.0f;
}
