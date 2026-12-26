/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x24 - 8];
    f32 f24;
    u8 pad28[0x36 - 0x28];
    u16 f36;
    u8 pad38[0x100 - 0x38];
    f32 f100;
    u8 pad104[0x150 - 0x104];
    vu0_q f150;
} Mover;

typedef struct {
    u8 pad0[8];
    f32 f8;
} Hit;

extern vu0_q collision_hit_point;
extern Mover *moby_get_motion_vars_pal(void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* Starts a jump of the moby with the given velocity, and walks along the falling half of the arc in steps of six frames to
 * find the height at which it lands; f100 stays 0 if nothing is hit. Returns 0 if the moby cannot move. */
s32 moby_motion_launch(Moby *moby, vu0_q velocity) {
    vu0_q next[1];
    vu0_q last[1];
    vu0_q top, step, flat;
    Mover *mover = moby_get_motion_vars_pal(moby);
    f32 gravity, rise, time, height;
    s32 i;

    if (mover == 0) {
        return 0;
    }
    mover->f150 = velocity;
    mover->f100 = 0.0f;
    gravity = mover->f24 * 0.00040000002f;
    rise = vec_z(velocity);
    time = rise / gravity;
    height = fabs_asm(rise * rise / (gravity * 2.0f));
    step = vu0_scale_xyz(velocity, vu0_float_x(time));
    top = vu0_add_xyz(moby->position, step);
    top = vu0_set_z(top, vu0_float_x(vec_z(moby->position) + height));
    flat = vu0_set_z(velocity, vu0_const_x(0));
    last[0] = top;
    for (i = 1; i < 20; i++) {
        next[0] = vu0_add_xyz(top, vu0_scale_xyz(flat, vu0_float_x((f32)(i * 6))));
        next[0] = vu0_sub_z(next[0], vu0_float_x(mover->f24 * 0.00040000002f * 0.5f * 36.0f * (f32)(i * i)));
        if (vec_z(next[0]) <= 0.0f) {
            break;
        }
        mover->f36++;
        if (coll_test_line(&last[0], &next[0], 0x12, moby, 0)) {
            mover->f100 = vu0_lane_z(collision_hit_point) + 0.3f;
            break;
        }
        last[0] = next[0];
    }
    mover->f4 |= 0x1000;
    return 1;
}
