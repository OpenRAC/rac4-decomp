/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef union { vu0_q q; f32 f[4]; } Vec;
struct { f32 v; } camera_pivot_sweep_radius = {0.4f};
typedef struct {
    vu0_q rows[3];
    vu0_q pos;
    Vec angles;
    s32 pad50;
    f32 f54_[0];
} Head;
typedef struct {
    Vec rows[3];
    vu0_q position;
    f32 yaw, roll, f48, f4C, f50, f54;
    u8 pad58[4];
    f32 f5C, pitch;
    s32 f64;
    f32 f68, f6C, f70, f74, f78, f7C;
    s32 f80;
    s16 f84, f86;
    s32 f88, f8C;
    u8 pad90[0x10];
    vu0_q fA0;
    s32 fB0;
    f32 fB4, fB8;
    s32 fBC;
    u8 padC0[0x30];
    vu0_q fF0;
    u8 pad100[0x20];
    f32 f120;
    u8 pad124[8];
    s32 f12C;
    u8 pad130[4];
    f32 pivot_sweep_radius;
    s32 f138;
    u8 pad13C[4];
    vu0_q f140;
} HeroCamera;
/* The rotation matrix of three angles. */
static __inline__ void euler_matrix(Vec *rows, f32 ax, f32 ay, f32 az) {
    f32 t[2];
    vu0_q lanes;
    s32 vf15;
    vu0_q xy;
    f32 sa, ca, sb, cb, sc, cc, sasb, casb;

    lanes = vu0_call_c60(ax, vf15);
    t[0] = vec_x(lanes);
    t[1] = vec_x(__builtin_prot3w(lanes));
    sa = t[0];
    ca = t[1];
    lanes = vu0_call_c60(ay, vf15);
    t[0] = vec_x(lanes);
    t[1] = vec_x(__builtin_prot3w(lanes));
    sb = t[0];
    cb = t[1];
    lanes = vu0_call_c60(az, vf15);
    t[0] = vec_x(lanes);
    t[1] = vec_x(__builtin_prot3w(lanes));
    sc = t[0];
    cc = t[1];
    sasb = sa * sb;
    casb = ca * sb;
    rows[0].q = vu0_join(vu0_quad_floats(cb * cc, cb * sc), vu0_z_and_zero(-sb));
    rows[1].q = vu0_join(vu0_quad_floats(cc * sasb - ca * sc, ca * cc + sasb * sc), vu0_z_and_zero(cb * sa));
    xy = vu0_quad_floats(casb * cc + sa * sc, -cc * sa + casb * sc);
    rows[2].q = vu0_join(xy, vu0_z_and_zero(ca * cb));
}
/* Resets a camera-like object: angles (0, pitch, yaw), position and default tuning. */
void camera_state_reset(HeroCamera *o, vu0_q *pos, s32 arg2, f32 yaw, f32 pitch) {
    Vec angles;

    o->roll = 0.0f;
    o->f48 = 0.12566371f;
    o->f4C = 0.06283186f;
    o->f50 = 0.0050265486f;
    o->f54 = 0.002792527f;
    o->f5C = 0.5f;
    o->f68 = 0.041887905f;
    o->f6C = 0.0020943952f;
    o->f70 = 0.6f;
    o->f74 = 0.666f;
    o->f78 = 0.85f;
    o->f7C = 0.34906584f;
    o->fBC = arg2;
    o->f120 = 45.0f;
    o->fB4 = 1.48352981f;
    o->fB8 = -1.48352981f;
    o->yaw = yaw;
    o->pitch = pitch;
    o->f64 = 0;
    o->f86 = 0;
    o->f88 = 0;
    o->f84 = 0;
    o->f80 = 0;
    o->f12C = 0;
    o->f138 = 0;
    o->f8C = 0;
    o->fB0 = 0;
    qzero_r(&o->fA0);
    angles.f[0] = 0.0f;
    angles.f[1] = pitch;
    angles.f[2] = yaw;
    angles.f[3] = 0.0f;
    euler_matrix(o->rows, o->roll, pitch, yaw);
    o->fF0 = o->rows[0].q;

    o->position = *pos;
    o->f140 = *pos;
    o->pivot_sweep_radius = camera_pivot_sweep_radius.v;
}
