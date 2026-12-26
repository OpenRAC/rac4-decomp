#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[8];
    f32 f2C;
    u8 f30;
    u8 f31;
    u16 f32;
    u16 mode_flags;
    u8 pad36[2];
    s64 f38;
    u8 pad40[0x30];
    f32 f70;
    u8 pad74[0x38];
    char *vars;
    u8 padB0[8];
    void *parent;
    u8 padBC[4];
    vu0_q rows[3];
    vu0_q rot;
} Moby;

typedef struct {
    vu0_q vel;
    Moby *owner;
    f32 speed;
    u8 pad18[8];
    f32 f20;
    s32 f24;
} BlastProjectilePvars;

extern Moby *moby_spawn_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void particle_spawn_flat_ring(vu0_q *, s32, u32, s32, s32, u128, f32, f32, f32, s32);
f32 D_L01_00222450 = 0.0001f;
u32 blast_muzzle_outer_ring_color_l01 = 0x80103080;
u32 blast_muzzle_inner_ring_color_l01 = 0xFFFFFFFF;
extern s32 D_L00_00222390[2];

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

static __inline__ void set_rows(Moby *moby) {
    f32 *rot = (f32 *)&moby->rot;
    f32 t[2];
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;
    vu0_q q;

    q = vu0_call_c60(rot[0], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sa = t[0];
    ca = t[1];
    q = vu0_call_c60(rot[1], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sb = t[0];
    cb = t[1];
    q = vu0_call_c60(rot[2], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sc = t[0];
    cc = t[1];
    ss = sa * sb;
    cs = ca * sb;
    moby->rows[0] = make_row(cb * cc, cb * sc, -sb, 0.0f);
    moby->rows[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa, 0.0f);
    moby->rows[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb, 0.0f);
}

/* Spawn a blast projectile flying from its owner, with two glow effects. */
Moby *blast_projectile_spawn(Moby *owner, vu0_q *velocity, vu0_q *position, f32 speed) {
    Moby *shot = moby_spawn_pal(0xEA5, 0x80);
    if (shot) {
        BlastProjectilePvars *vars;
        f32 scale;
        shot->f30 = 255;
        shot->f32 = 255;
        shot->f31 = 1;
        shot->state = 0;
        vars = (BlastProjectilePvars *)shot->vars;
        shot->f38 = owner->f38;
        shot->position = *position;
        vars->vel = *velocity;
        vars->owner = owner;
        shot->parent = owner;
        vars->speed = speed;
        vars->f20 = 0.15f;
        shot->mode_flags |= 0x208;
        shot->rot = owner->rot;
        set_rows(shot);
        shot->mode_flags |= 0x100;
        shot->alpha = 128;
        shot->f70 = D_L01_00222450;
        vars->f24 = 0;
        scale = rand_range_pal(8.0f, 10.0f);
        particle_spawn_flat_ring(&shot->position, 12, blast_muzzle_outer_ring_color_l01, 0, 10, *(vu0_q *)D_L00_00222390, scale * 0.3f, scale, 0.0f, 0);
        particle_spawn_flat_ring(&shot->position, 12, blast_muzzle_inner_ring_color_l01, 1, -10, *(vu0_q *)D_L00_00222390, scale * 0.04f, scale * 0.4f, 0.0f, 0);
    }
    return shot;
}
