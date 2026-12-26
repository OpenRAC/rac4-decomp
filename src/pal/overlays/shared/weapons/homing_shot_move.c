/* cflags: -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x20];
    f32 phase;
    u8 pad24[4];
    f32 pitch;
    f32 yaw;
    vu0_q start;
    vu0_q velocity;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
} Moby;

extern void homing_shot_steer_to_point(Vars *, vu0_q *, vu0_q *, vu0_q *, f32, f32);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Moves a shot for one frame: in state 2 it turns the velocity by fixed pitch and yaw steps,
   otherwise it follows its curve. */
void homing_shot_move(Moby *moby, Vars *vars) {
    if (moby->state == 2) {
        vu0_q m[3];
        f32 angle[4];
        vu0_q velocity;

        angle[0] = 0.0f;
        angle[1] = vars->pitch;
        angle[2] = vars->yaw;
        angle[3] = 0.0f;
        euler_basis(m, angle);
        velocity = vu0_turn(vars->velocity, m);
        vars->velocity = velocity;
        moby->position = vu0_add_xyz(moby->position, velocity);
    } else {
        f32 phase = vars->phase + 0.030000001f;

        phase = phase < 1.0f ? phase : 1.0f;
        vars->phase = phase;
        homing_shot_steer_to_point(vars, &vars->start, &moby->position, &vars->velocity, phase, 1.0f);
    }
}
