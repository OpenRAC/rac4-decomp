/* cflags: -mvu0-use-vf0-vf3 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q up_direction;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    s32 pad54[3];
    u32 f60;
    u32 f64;
    u32 f68;
    s32 f6C;
    s16 f70;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} Trail;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern Trail shot_trail_effect_defaults;

extern s32 shatter_explosion_spawn_simple(Trail *, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

static __inline__ vu0_q scaled(const vu0_q *v, vu0_q k) {
    return vu0_scale_xyz(*v, k);
}

/* Burst of a shot: a trail and three pieces thrown away from the ground.
 * The size and the count of the trail are smaller when f40 is 0. */
void explosive_shot_burst_spawn(Moby *moby, vu0_q forward, vu0_q up) {
    Trail trail;
    vu0_q velocity;
    s32 trail_count;
    s32 i;
    Vars *vars;
    u32 basis;
    vu0_q *pos;

    vars = moby->vars;
    trail = shot_trail_effect_defaults;
    trail.f38 = rand_range(0.4f, 1.0f);
    trail.f34 = 1.0f;
    trail.f74 = 1.4f;
    trail.up_direction = up;
    trail.f30 = 10.0f;
    trail.f40 = 0x1E;
    trail.f70 = 2;
    trail.f4C = 0.45f;
    trail.f48 = 0x28;
    trail.f3E = 0xA;
    trail.f42 = 0xF;
    trail.f4A = 0xF;
    trail.f3C = 0xF;
    trail.f50 = 2.0f;
    trail_count = 5;
    if (vars->f40 == 0) {
        trail_count = 2;
        trail.f3C = 7;
        trail.f3E = 5;
    }
    basis = (u32)moby->basis;
    pos = &moby->pos;
    trail.position = moby->pos;
    shatter_explosion_spawn_simple(&trail, trail_count);
    for (i = 0; i < 3; i++) {
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = scaled(&forward, vu0_lit_x_once(0.002777778f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(rand_range(3.0f, 7.0f) * 0.016666668f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(rand_range(5.0f, -5.0f) * 0.016666668f));
        velocity = vu0_scale_xyz(up, vu0_const_x(0x3DAAAAAB));
        mode = rand_below(3) ? 0 : 2;
        piece = func_00414308(pos, &velocity, rand_int(0x78, 0x96), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= rand_range(0.75f, 1.25f);
        }
    }
}
