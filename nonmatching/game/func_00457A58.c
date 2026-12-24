/* Not matching yet: SIZE ours 696 / disc 684 (tools/try_func.py func_00457A58 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
extern f32 D_0021ECFC;
typedef union { vu0_q q; f32 f[4]; } Vec;
typedef struct {
    vu0_q rows[3];
    vu0_q pos;
    Vec angles;
    s32 pad50;
    f32 f54_[0];
} Head;
typedef struct {
    Vec rows[3];
    vu0_q f30;
    f32 f40, f44, f48, f4C, f50, f54;
    u8 pad58[4];
    f32 f5C, f60;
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
    f32 f134;
    s32 f138;
    u8 pad13C[4];
    vu0_q f140;
} Obj;
#define SIN_COS(a, s_, c_) do { vu0_q v = vu0_mp_c60(a); t[0] = vec_x(v); t[1] = vec_y(v); s_ = t[0]; c_ = t[1]; } while (0)
static __inline__ void euler_matrix(Vec *rows, f32 ax, f32 ay, f32 az) {
    f32 sa, ca, sb, cb, sc, cc;
    f32 t[2];
    SIN_COS(ax, sa, ca);
    SIN_COS(ay, sb, cb);
    SIN_COS(az, sc, cc);
    rows[1].q = vu0_pack(vu0_pair(vu0_word(sa * sb * cc - ca * sc), vu0_word(ca * cc + sa * sb * sc)),
                             vu0_pair(vu0_word(sa * cb), 0));
    rows[2].q = vu0_pack(vu0_pair(vu0_word(ca * sb * cc + sa * sc), vu0_word(ca * sb * sc - cc * sa)),
                             vu0_pair(vu0_word(ca * cb), 0));
    rows[0].q = vu0_pack(vu0_pair(vu0_word(cb * cc), vu0_word(cb * sc)), vu0_pair(vu0_word(-sb), 0));
}
// Resets a camera-like object: angles (0, pitch, yaw), position and default tuning.
void func_00457A58(Obj *o, vu0_q *pos, s32 arg2, f32 yaw, f32 pitch) {
    Vec angles;
    o->f44 = 0.0f;
    angles.f[0] = 0.0f;
    angles.f[1] = pitch;
    angles.f[2] = yaw;
    angles.f[3] = 0.0f;
    euler_matrix(o->rows, o->f44, pitch, yaw);
    o->fF0 = o->rows[0].q;
    o->f48 = 0.104719758f;
    o->f4C = 0.052359879f;
    o->f50 = 0.0034906585f;
    o->f54 = 0.00193925f;
    o->f70 = 0.6f;
    o->f74 = 0.666f;
    o->f78 = 0.85f;
    o->f7C = 0.34906585f;
    o->f120 = 45.0f;
    o->f5C = 0.5f;
    o->f68 = 0.034906585f;
    o->f6C = 0.001454441f;
    o->fBC = arg2;
    o->fB4 = 1.48352986f;
    o->fB8 = -1.48352986f;
    o->f40 = yaw;
    o->f60 = pitch;
    o->f64 = 0;
    o->f86 = 0;
    o->f88 = 0;
    o->f84 = 0;
    o->f80 = 0;
    o->f12C = 0;
    o->f138 = 0;
    o->f8C = 0;
    o->fB0 = 0;
    qzero(&o->fA0);
    o->f30 = *pos;
    o->f140 = *pos;
    o->f134 = D_0021ECFC;
}
