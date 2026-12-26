/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x18];
    f32 top_speed;
    f32 f1C;
    f32 scale;
    u8 pad24[0xC];
    vu0_q target;
    vu0_q velocity;
} BossShotMover;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x9F];
    vu0_q matrix[3];
    f32 angles[3];
} Moby;

extern f32 angle_add_pal(f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern void station_boss_shot_steer(BossShotMover *, vu0_q *, vu0_q *, vu0_q *, f32, f32);

/* The length of v's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The rotation matrix of three angles. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->matrix[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->matrix[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->matrix[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Turns a flying object along its velocity, builds its matrix, and moves it: freely in state 2, else towards its target. */
void station_boss_shot_move(Moby *moby, BossShotMover *mover) {
    moby->angles[0] = angle_add_pal(moby->angles[0], 0.14660767f);
    moby->angles[1] = -math_atan2_pal(length_xy(mover->velocity), vu0_lane_z(mover->velocity));
    moby->angles[2] = math_atan2_pal(vec_x(mover->velocity), vec_y(mover->velocity));
    euler_basis(moby, moby->angles);
    if (moby->state == 2) {
        moby->position = vu0_add_xyz(moby->position, mover->velocity);
    } else {
        mover->scale = mover->scale + 6.0000002e-05f < 1.0f ? mover->scale + 6.0000002e-05f : 1.0f;
        station_boss_shot_steer(mover, &mover->target, &moby->position, &mover->velocity, mover->scale, 1.0f);
    }
}
