/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x18];
    f32 f18;
    u8 pad1C[0x74 - 0x1C];
    f32 pitch_rate;
    f32 yaw_rate;
    u8 pad7C[0x90 - 0x7C];
    vu0_q goal;
    vu0_q velocity;
} MissileVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20;
} Moby;

extern f32 math_atan2(f32, f32);
extern void missile_spring_toward(MissileVars *, vu0_q *, vu0_q *, vu0_q *, f32, f32);
extern void missile_push_trail_end(Moby *, MissileVars *, s32, vu0_q);

typedef struct {
    f32 angle[4];
} Turn;

/* The rotation matrix of three angles. The calls stand on one line: equal angles then share one word. */
static __inline__ void euler_basis(vu0_q *basis, const f32 *angle) {
    vu0_q xy, first, second, third;
    f32 sc[2];
    vu0_q vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    first = vu0_call_c60_vf(angle[0], vf15); second = vu0_call_c60_vf(angle[1], vf15);
    sc[0] = vec_x(first);
    sc[1] = vec_x(__builtin_prot3w(first));
    sx = sc[0];
    cx = sc[1];
    sc[0] = vec_x(second);
    sc[1] = vec_x(__builtin_prot3w(second));
    sy = sc[0];
    cy = sc[1];
    third = vu0_call_c60_vf(angle[2], vf15);
    sc[0] = vec_x(third);
    sc[1] = vec_x(__builtin_prot3w(third));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    basis[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* The length of v's x and y, through the stack. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Moves a sprung object: while flying it turns its velocity by its pitch and yaw and moves along it,
 * otherwise it springs toward its target, and then updates its wheels. */
void missile_move(Moby *moby, MissileVars *vars) {
    if (moby->pad20 == 4) {
        vu0_q basis[3];
        f32 pitch = math_atan2(length_xy(vars->velocity), vu0_lane_z(vars->velocity));
        Turn turn;

        if (-1.4835298f < pitch) {
            turn.angle[0] = 0.0f;
            turn.angle[1] = vars->pitch_rate;
            turn.angle[2] = vars->yaw_rate;
            turn.angle[3] = 0.0f;
            euler_basis(basis, turn.angle);
        } else {
            turn.angle[0] = 0.0f;
            turn.angle[1] = 0.0f;
            turn.angle[2] = vars->yaw_rate;
            turn.angle[3] = 0.0f;
            euler_basis(basis, turn.angle);
        }
        vars->velocity = vu0_turn(vars->velocity, basis);
        moby->position = vu0_add_xyz(moby->position, vars->velocity);
    } else if (moby->pad20 == 6 || moby->pad20 == 7) {
        missile_spring_toward(vars, &vars->goal, &moby->position, &vars->velocity, 5.0f, 1.0f);
    } else if (moby->pad20 != 2 && moby->pad20 != 5 && moby->pad20 != 9) {
        missile_spring_toward(vars, &vars->goal, &moby->position, &vars->velocity, vars->f18 * vars->f18, 1.0f);
    }
    missile_push_trail_end(moby, vars, 0, vu0_scale_xyz(vars->velocity, vu0_const_x(0xBF800000)));
}
