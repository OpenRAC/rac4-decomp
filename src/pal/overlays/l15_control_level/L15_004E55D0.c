/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q plane_normal;
    f32 f30;
    f32 piece_speed;
    f32 scale;
    s16 first_count_max;
    s16 first_count_min;
    s16 first_life_max;
    s16 first_life_min;
    s16 second_count_max;
    s16 second_count_min;
    s16 f48;
    s16 second_life;
    f32 second_size;
    f32 spawn_distance;
    s32 pad54[3];
    u32 first_color;
    u32 second_color;
    u32 f68;
    s32 alt_blend_chance;
    s16 fuse_frames;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} ShatterExplosionDesc;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    void *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern ShatterExplosionDesc control_boss_shot_explosion_params;
extern vu0_q D_L15_0023FFE0;
extern s32 D_00222C50[2];

extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void shatter_explosion_spawn(ShatterExplosionDesc *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Explosion of a shot: a trail burst, and three to seven pieces thrown away from the ground. */
void func_L15_004E55D0__pal(Moby *moby, vu0_q *pos, f32 radius, f32 damage) {
    ShatterExplosionDesc trail;
    vu0_q velocity;
    s32 count;
    s32 i;

    if (damage > 0.0f) {
        moby_damage_sphere(moby, *pos, 0x801, 0, radius, damage, 1.0f, 1, 0);
    }
    trail = control_boss_shot_explosion_params;
    trail.scale = rand_range_pal(0.4f, 1.0f);
    trail.piece_speed = 1.0f;
    trail.f74 = 1.4f;
    trail.plane_normal = D_L15_0023FFE0;
    trail.f30 = 6.0f;
    trail.first_life_min = 0x23;
    trail.first_life_max = 0x2D;
    trail.fuse_frames = 2;
    trail.second_size = 0.45f;
    trail.f48 = 0x28;
    trail.first_count_min = 0xA;
    trail.second_life = 0xF;
    trail.first_count_max = 0xF;
    trail.spawn_distance = 2.0f;
    trail.position = *pos;
    shatter_explosion_spawn(&trail, 5, 0);
    count = rand_int_pal(3, 7);
    for (i = 0; i < count; i++) {
        vu0_q *up = &D_L15_0023FFE0;
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = *(vu0_q *)D_00222C50;
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(rand_range_pal(3.0f, 7.0f) * 0.020000001f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(rand_range_pal(5.0f, -5.0f) * 0.020000001f));
        velocity = vu0_scale_xyz(*up, vu0_lit_x(0.10000001f));
        mode = rand_below_pal(3) == 0;
        piece = func_00414308(&moby->pos, &velocity, rand_int_pal(0x64, 0x7D), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= rand_range_pal(0.75f, 1.25f);
        }
    }
}
