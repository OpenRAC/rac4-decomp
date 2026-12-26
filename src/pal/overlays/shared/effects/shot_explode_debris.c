/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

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
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    void *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern Trail shot_trail_effect_defaults;
extern s32 D_L00_00222390[2];

extern u8 *moby_get_motion_vars_pal(Moby *);
extern void shatter_explosion_spawn_simple(Trail *, s32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3F800000, 0);

    return vu0_join(xy, zw);
}

static __inline__ void scale_by(vu0_q *v, vu0_q factor) {
    *v = vu0_scale_xyz(*v, factor);
}

/* Explosion of a shot: a trail burst, and three to seven pieces thrown away from the ground, with a burst and two flashes. */
void shot_explode_debris(Moby *moby) {
    Trail trail;
    vu0_q velocity;
    s32 count;
    s32 i;
    vu0_q color = *(vu0_q *)D_L00_00222390;
    u8 *owner = moby_get_motion_vars_pal(moby);

    if (owner != NULL) {
        color = *(vu0_q *)(owner + 0x120);
    }
    trail = shot_trail_effect_defaults;
    trail.f38 = rand_range_pal(0.8f, 2.0f);
    trail.f34 = 4.0f;
    trail.f74 = 8.0f;
    trail.up_direction = up_axis();
    trail.f30 = 10.0f;
    trail.f42 = 0x46;
    trail.f40 = 0x6E;
    trail.f70 = 2;
    trail.f4C = 0.45f;
    trail.f4A = 0xF;
    trail.f48 = 0x28;
    trail.f3E = 0x14;
    trail.f3C = 0x1E;
    trail.f50 = 4.0f;
    trail.position = moby->pos;
    shatter_explosion_spawn_simple(&trail, 0xF);
    count = rand_int_pal(3, 7);
    for (i = 0; i < count; i++) {
        vu0_q *velocity_ref = &velocity;
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = trail.up_direction;
        scale_by(&velocity, vu0_lit_x(0.0040000007f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(rand_range_pal(3.0f, 7.0f) * 0.020000001f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(rand_range_pal(5.0f, -5.0f) * 0.020000001f));
        velocity = vu0_scale_xyz(trail.up_direction, vu0_lit_x(0.10000001f));
        mode = rand_below_pal(3) ? 0 : 2;
        piece = func_00414308(&trail.position, velocity_ref, rand_int_pal(0x64, 0x7D), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= rand_range_pal(0.75f, 1.25f);
        }
    }
    explosion_spawn(moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800,
                  0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  *(vu0_q *)D_L00_00222390);
    moby_spawn_particles_pal(moby, 0xFC0, color, 1, 0x32, -1.0f, 4.0f, 8.0f, 4.0f, 8.0f, 0xFF, 10.0f, 190.0f, 0xB4, 0, 0);
    moby_spawn_particles_pal(moby, 0xFC0, *(vu0_q *)D_L00_00222390, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
    sound_play_moby_pal(2, 0, moby);
}
