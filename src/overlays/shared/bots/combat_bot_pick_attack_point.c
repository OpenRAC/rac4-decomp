/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern s32 D_002239D0;
extern vu0_q combat_bot_get_target_position(Moby *);
extern f32 rand_range(f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A random point up to 10 from the target, within 50 degrees of the direction to the moby, less the unit vector that points to the moby. */
vu0_q combat_bot_pick_attack_point(Moby *moby) {
    vu0_q target = combat_bot_get_target_position(moby);
    vu0_q step = moby->position;
    f32 reach = rand_range(0.0f, 10.0f);
    f32 angle, y;

    step = vu0_sub_xyz(step, target);
    y = vu0_lane_y(step);
    angle = math_atan2(vu0_lane_x(step), y);
    angle = angle_add(angle, rand_range(-0.87266463f, 0.87266463f));
    return vu0_sub_xyz(vu0_add_xyz(target, vector_level_from_angle(&D_002239D0, reach, angle)), unit_of(step));
}
