/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x83];
    u8 f83;
    u8 pad84[0x3BC];
    vu0_q target_position;
    u8 pad450[0x10];
    f32 f460;
    f32 f464;
    f32 f468;
    u8 pad46C[0xC];
    f32 yaw_speed;
} FlyingRiderVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    FlyingRiderVars *pvars;
    u8 padB0[0x48];
    f32 yaw;
} Moby;

extern vu0_q flying_rider_get_offset_point(Moby *, f32, f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_approach_accel(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void moby_motion_move(Moby *, vu0_q, f32);

/* Sets a float by its address. */
static __inline__ void set_f(f32 *p, f32 value) {
    *p = value;
}

/* Turns an object towards its target at a limited rate and moves it to the place that its joint calls for. */
void flying_rider_move_to_offset(Moby *moby) {
    FlyingRiderVars *vars = moby->pvars;
    f32 yaw;
    vu0_q place, way;
    f32 angle, x, y;

    place = flying_rider_get_offset_point(moby, vars->f460, vars->f464, vars->f468);
    set_f(&yaw, moby->yaw);
    way = vu0_sub_xyz(place, moby->position);
    x = vec_x(vars->target_position) - vec_x(place);
    y = vec_y(vars->target_position) - vec_y(place);
    angle = math_atan2(x, y);
    angle_approach_accel(&yaw, &vars->yaw_speed, 0, angle, 0.0069813174f, 0.0069813174f, 0.20943953f);
    vars->f83 = 1;
    moby_motion_move(moby, way, yaw);
    vars->f83 = 0;
}
