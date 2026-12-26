/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x70];
    f32 scale;
} Moby;

extern vu0_q *moby_joint_position(Moby *, s32);

/* Gives a direction of the object, scaled by the object's own size. */
void moby_joint_get_scaled_position(Moby *moby, s32 index, vu0_q *out) {
    f32 scale = moby->scale * (1.0f / 1024.0f);

    *out = vu0_scale_xyz(*moby_joint_position(moby, index), vu0_float_x(scale));
}
