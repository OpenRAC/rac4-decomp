/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x83];
    u8 busy;
    u8 pad84[0x440 - 0x84];
    vu0_q target;
    u8 pad450[0x10];
    f32 distance;
    f32 yaw;
    f32 pitch;
    u8 pad46C[0xC];
    f32 turnSpeed;
} State;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    State *pvars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

extern vu0_q flying_rider_get_offset_point(f32, f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_approach_accel_pal(f32 *pos, f32 target, f32 *vel, f32 step, f32 accel, f32 maxSpeed, s32 mode);
extern void moby_motion_move(Moby *, vu0_q, f32);

/* The angle from one point to another in the ground plane. */
static __inline__ f32 heading(const vu0_q *from, const vu0_q *to) {
    return math_atan2_pal(vec_x(*to) - vec_x(*from), vec_y(*to) - vec_y(*from));
}

/* Moves the object to its place on the circle and turns it towards the target. */
void flying_rider_move_to_offset(Moby *moby) {
    State *state = moby->pvars;
    vu0_q place = flying_rider_get_offset_point(state->distance, state->yaw, state->pitch);
    f32 yaw = moby->yaw;
    vu0_q way = vu0_sub_xyz(place, moby->position);
    f32 wanted = heading(&place, &state->target);

    angle_approach_accel_pal(&yaw, wanted, &state->turnSpeed, 0.010053097f, 0.010053097f, 0.08f * 3.1415927f, 0);
    state->busy = 1;
    moby_motion_move(moby, way, yaw);
    state->busy = 0;
}
