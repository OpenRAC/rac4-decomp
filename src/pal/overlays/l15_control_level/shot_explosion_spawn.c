/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q f20;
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

extern Trail shot_trail_effect_defaults_pal;
extern s32 D_00222C50[2];

extern s32 moby_get_motion_vars_pal(Moby *);
extern void shatter_explosion_spawn_simple(Trail *, s32);
extern s32 explosion_spawn(vu0_q, f32, f32, f32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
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

/* Explodes a shot: leaves a trail burst, throws three to seven pieces, adds an explosion with
   two particle flashes and plays a sound. */
void shot_explosion_spawn(Moby *moby) {
    Trail trail;
    vu0_q velocity;
    s32 count;
    s32 i;
    vu0_q pos;
    vu0_q *color = (vu0_q *)D_00222C50;
    vu0_q lift = vu0_const_x(0xC0000000);

    moby_get_motion_vars_pal(moby);
    trail = shot_trail_effect_defaults_pal;
    trail.f38 = rand_range_pal(2.4f, 6.0f);
    pos = moby->pos;
    pos = vu0_add_z(pos, lift);
    trail.f34 = 4.0f;
    trail.f74 = 8.0f;
    trail.f20 = up_axis();
    trail.f30 = 2.0f;
    trail.f42 = 0x78;
    trail.f40 = 0xA0;
    trail.f70 = 2;
    trail.f4C = 0.45f;
    trail.f4A = 0xF;
    trail.f48 = 0x28;
    trail.f3E = 0x14;
    trail.f3C = 0x1E;
    trail.f50 = 14.0f;
    trail.position = pos;
    shatter_explosion_spawn_simple(&trail, 0xF);
    count = rand_int_pal(3, 7);
    for (i = 0; i < count; i++) {
        f32 rate = 0.020000001f;
        vu0_q *v = &velocity;
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = trail.f20;
        scale_by(v, vu0_lit_x(0.0040000007f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(rand_range_pal(0.0f, 0.0f) * rate));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(rand_range_pal(15.0f, -15.0f) * rate));
        velocity = vu0_scale_xyz(trail.f20, vu0_lit_x(0.10000001f));
        mode = rand_below_pal(3) ? 0 : 2;
        piece = func_00414308(&trail.position, v, rand_int_pal(0x43, 0x60), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= rand_range_pal(0.90000004f, 1.5f);
        }
    }
    explosion_spawn(pos, 2.0f, 0.0f, 0.0f, 0, 0x19, 0x14, 0x14, 2.0f, 0x14, 0x2D, 2, 0, 1, 0, 0, 0, 0, 0x80800,
                  0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  *color);
    moby_spawn_particles_pal(moby, 0xFFFF, *color, 1, 0x23, -1.0f, 10.0f, 20.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f, 0xC8, 1, 0);
    moby_spawn_particles_pal(moby, 0xFFFF, *color, 1, 0x23, -1.0f, 10.0f, 20.0f, 2.0f, 4.0f, 0xFF, -1.0f, -1.0f, 0xC8, 1, 0);
    sound_play_moby_pal(0, 0, moby);
}
