/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q rotation;
    u8 pad20[0x20];
    f32 angle[4];
    f32 speed[4];
    f32 rise;
    s32 rise_delay;
    s32 sound;
    s32 f6C;
    vu0_q sunk_position;
    vu0_q home_position;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x11];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x62];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
} Moby;

/* Builds a vector from four floats. */
static __inline__ vu0_q make(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* Returns the quaternion of the rotation given by three angles. */
static __inline__ vu0_q euler_quat(const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;

    vu0_sin_cos(angle[0] * 0.5f, sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1] * 0.5f, sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2] * 0.5f, sc, vf15);
    sz = sc[0];
    cz = sc[1];
    cxsz = cx * sz;
    sxcz = sx * cz;
    cxcz = cx * cz;
    sxsz = sx * sz;
    return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

/* Stores three floats in the first three elements of v. */
static __inline__ void set3(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Starts the platform: tips it on its side, clears its speeds, notes where it stands and sinks it by 15. */
void tilting_platform_init_l13(Moby *moby) {
    Vars *vars = moby->vars;

    moby->flags |= 1;
    moby->f31 = 0;
    moby->collision = 0;
vars->angle[0] = 0.0f;
    vars->angle[1] = 1.5184364f;
    vars->angle[2] = 0.0f;
    vars->rotation = euler_quat(vars->angle);
    set3(vars->speed, 0.0f, 0.0f, 0.0f);
    vars->rise = 0.0f;
    vars->home_position = moby->pos;
    vars->sunk_position = moby->pos;
    moby->pos = vars->sunk_position = vu0_add_z(vars->sunk_position, vu0_const_x(0xC1700000));
    vars->sound = -1;
}
