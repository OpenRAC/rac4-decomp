/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x24];
    f32 gravity;
} Body;

extern Body *moby_get_motion_vars_pal(void *);
extern s32 moby_motion_launch(Moby *, vu0_q);

/* Throws the object at the target over an arc of the given height; the speed is per frame. start[0] is read before it is set,
 * as on the disc: velocity takes only its w, all that is left. */
s32 moby_jump_to(Moby *o, vu0_q target, f32 height) {
    vu0_q start[1], velocity, d;
    f32 gravity, time;
    Body *body = moby_get_motion_vars_pal(o);

    if (body == 0) return 0;
    gravity = body->gravity;
    d = vu0_sub_xyz(target, o->position);
    velocity = vu0_set_z(start[0], vu0_float_x(sqrt_asm((gravity + gravity) * height)));
    time = (vec_z(velocity) + sqrt_asm((gravity + gravity) * (height - vec_z(d)))) / gravity;
    velocity = vu0_set_xy(velocity, vu0_scale_xyz(d, vu0_float_x(1.0f / time)));
    return moby_motion_launch(o, vu0_scale_xyz(velocity, vu0_const_x(0x3CA3D70B)));
}
