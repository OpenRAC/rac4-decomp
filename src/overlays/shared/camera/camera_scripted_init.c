/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/levels.h"
typedef struct {
    vu0_q velocity;
    f32 stiffness;
    f32 damping;
    f32 limit;
    s16 active;
} Spring;

typedef struct {
    vu0_q velocity;
    vu0_q target;
    f32 stiffness;
    f32 damping;
    f32 limit;
    s16 active;
} MoveSpring;

typedef struct {
    Spring turn;
    u8 pad20[0x10];
    MoveSpring move;
    u8 pad60[0xC0 - 0x60];
    s32 mode;
} State;

typedef struct {
    vu0_q basis[3];
    u8 pad30[0x10];
    f32 angle[4];
    u8 pad50[0x20];
    State *state;
    u8 pad74[0x7E - 0x74];
    s16 h7E;
} Rig;

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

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
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Starts a rig in mode 4: both springs at rest with their constants, and its basis from its angles. */
void camera_scripted_init(Rig *rig) {
    vu0_q m[4];
    Spring *spring;
    MoveSpring *move;

    rig->state->mode = 4;
    move = &rig->state->move;
    move->stiffness = 0.05f;
    move->damping = 0.3f;
    move->limit = 1.0f;
    move->active = 1;
    qzero(&move->velocity);
    spring = &rig->state->turn;
    spring->stiffness = 0.3f;
    spring->damping = 0.3f;
    spring->limit = 1.0f;
    spring->active = 1;
    qzero_r(&spring->velocity);
    euler_basis(m, rig->angle);
    vu0_store_unit(&m[3]);
    rig->basis[0] = m[0];
    rig->basis[1] = m[1];
    rig->basis[2] = m[2];
    rig->h7E = 0;
}
