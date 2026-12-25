/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x70];
    f32 f70;
} Moby;

extern vu0_q *moby_joint_matrix(Moby *, s32);

/* Copies a joint matrix of an object and scales its place by the object's own size. */
void func_L01_00587A28(Moby *moby, s32 joint, vu0_q *out) {
    f32 scale = moby->f70 * (1.0f / 1024.0f);
    vu0_q *matrix = moby_joint_matrix(moby, joint);

    out[0] = matrix[0];
    out[1] = matrix[1];
    out[2] = matrix[2];
    out[3] = matrix[3];
    out[3] = vu0_scale_xyz(out[3], vu0_float_x(scale));
}
