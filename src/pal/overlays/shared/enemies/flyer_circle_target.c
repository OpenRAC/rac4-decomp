/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x494];
    f32 circle_turn_rate;
    f32 speed;
    u8 pad49C[0x2C];
    f32 circle_radius;
    f32 circle_speed;
    u8 pad4D0[0xD];
    u8 f4DD;
    u8 pad4DE[0x22];
    vu0_q circle_center;
} FlyerVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    FlyerVars *pvars;
} Moby;

extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void math_velocity_approach_accel(f32 *, f32, f32, f32, f32);
extern void moby_move_toward_point(Moby *, vu0_q, f32);

/* The offset of an angle and a length on the ground, w kept. */
static __inline__ void flat_offset(vu0_q *offset, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *offset = vu0_set_xyz(*offset, vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0)));
}

/* Lets a moby circle its centre: picks a radius and a speed, moves it one step on, or stops it. offset is read before it is
 * set, as on the disc: only its w is left. */
s32 flyer_circle_target(Moby *moby, s32 event) {
    FlyerVars *pvars = moby->pvars;

    switch (event) {
    case 0:
        pvars->f4DD = 0;
        pvars->circle_radius = rand_range_pal(8.0f, 13.0f);
        pvars->circle_speed = pvars->speed * 0.020000001f;
        break;
    case 1: {
        vu0_q offset;
        f32 angle;

        math_velocity_approach_accel(&pvars->circle_speed, 0.0f, 0.0028000001f, 0.0028000001f, 0.24000001f);
        angle = math_atan2_pal(vec_x(moby->position) - vec_x(pvars->circle_center), vec_y(moby->position) - vec_y(pvars->circle_center));
        angle = angle_add_pal(angle, pvars->circle_turn_rate * 0.017453292f);
        flat_offset(&offset, angle, pvars->circle_radius);
        moby_move_toward_point(moby, vu0_add_xyz(offset, pvars->circle_center), pvars->circle_speed);
        break;
    }
    case 4:
        func_00474368(moby, 3, -1);
        break;
    }
    return 1;
}
