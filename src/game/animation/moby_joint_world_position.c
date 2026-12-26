/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x38];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

extern vu0_q *moby_joint_position(Moby *, s32);

/* The world position of a joint. */
void moby_joint_world_position(Moby *moby, s32 joint, vu0_q *out) {
    f32 scale = moby->scale * 0.0009765625f;

    *out = vu0_scale_xyz(*moby_joint_position(moby, joint), vu0_float_x(scale));
    *out = vu0_turn(*out, moby->matrix);
    *out = vu0_add_xyz(*out, moby->position);
}
