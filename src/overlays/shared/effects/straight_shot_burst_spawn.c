/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q axis;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern vu0_q quaternion_half_turn_between(void *, vu0_q, vu0_q, s32);
extern f32 rand_angle(void);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);
extern void straight_shot_particles_spawn(Moby *, vu0_q, vu0_q);
extern void straight_shot_explode(Moby *, vu0_q, vu0_q);
extern s32 D_002239D0;

/* The quaternion of a turn about a unit axis, half the angle given. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_from_quad(vu0_call_c60(half, vf15));

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

static __inline__ void product(vu0_q *quat, vu0_q *turn, vu0_q *result) {
    quat_multiply(result, quat, turn);
}

/* Turns the object's direction by a random angle about its axis and sends both on. */
void straight_shot_burst_spawn(Moby *moby, vu0_q position) {
    Vars *vars = moby->vars;
    f32 half;
    vu0_q basis, xy, zw, from, turn, result;

    xy = vu0_pair_const_q(0, 0);
    zw = vu0_pair_const_q(0x3F800000, 0);
    basis = quaternion_half_turn_between(&D_002239D0, vars->axis, vu0_join(xy, zw), 1);
    half = rand_angle() * 0.5f;
    from = basis;
    turn = axis_quat(vars->axis, half);
    product(&from, &turn, &result);
    straight_shot_particles_spawn(moby, position, result);
    straight_shot_explode(moby, 0, vars->axis);
}
