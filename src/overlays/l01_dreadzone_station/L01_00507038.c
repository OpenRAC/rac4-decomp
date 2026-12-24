/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xA0];
    vu0_q rows[3];
} Moby;

extern s32 D_00222B28[1];
extern s32 D_0021DDB8[1];
extern u8 D_003AC008[];
extern void func_L00_005B8420(void *, vu0_q *, void *, s32, f32);

static __inline__ void scaled_frame(vu0_q *out, const vu0_q *rows, f32 scale) {
    vu0_q factor;

    out[0] = rows[0];
    out[1] = rows[1];
    out[2] = rows[2];
    vu0_store_unit(&out[3]);
    factor = vu0_float_x(scale);
    out[0] = vu0_scale_xyz(out[0], factor);
    out[1] = vu0_scale_xyz(out[1], factor);
    out[2] = vu0_scale_xyz(out[2], factor);
}

/* Draw the effect around the moby with its axes and four times its size, four above it. */
void func_L01_00507038(Moby *moby) {
    vu0_q matrix[4];
    vu0_q pos;

    if (moby == 0) {
        return;
    }
    pos = moby->pos;
    pos = vu0_add_z(pos, vu0_const_x(0x40800000));
    pos = vu0_set_w(pos, vu0_w_bits(0x40800000));
    scaled_frame(matrix, moby->rows, vec_w(pos));
    matrix[3] = pos;
    func_L00_005B8420(D_00222B28, matrix, D_003AC008, 0, (f32)(((s32)moby + D_0021DDB8[0]) % 60) / 60.0f);
}
