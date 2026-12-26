/* cflags: -mvu0-use-vf0-vf3 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q normal;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s32 f44;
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
    vu0_q f0;
    vu0_q impact;
    s32 player;
    s32 f24;
    s32 flags;
    f32 damage;
    u8 pad30[0x24];
    s32 color;
} ShotVars;

typedef struct Moby {
    u8 pad0[0xAC];
    ShotVars *vars;
    u8 padB0[8];
    struct Moby *parent;
    s16 classId;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

extern u8 *hero_pointers[];
extern s32 missile_colors[];
extern u8 sphere_hit_mobys[];
extern s32 D_00222C50[2];
extern Trail shot_trail_effect_defaults;

extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern void player_mobys_clear_collision(void);
extern void moby_damage_queue_list(Moby *, vu0_q, u8 *, s32, Moby *, s32, s32, s32, s32, f32, f32, f32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 color_mix_pal(s32, s32, f32);
extern f32 rand_range_pal(f32, f32);
extern void shatter_explosion_spawn_simple(Trail *, s32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Blows up a shot: damage, a burst and a trail in the shot's color, and three to seven pieces
 * thrown away from the ground. */
void shot_explode(Moby *moby) {
    Trail trail;
    vu0_q velocity;
    vu0_q forward;
    vu0_q up;
    ShotVars *vars = moby->vars;
    s32 hit;
    s32 count;
    s32 i;
    vu0_q *pos = &vars->impact;
    s32 player = vars->player;

    if (player >= 0 && hero_pointers[player] != NULL) {
        player = *(s32 *)(hero_pointers[player] + 0x2F14);
    } else {
        player = -1;
    }
    player_mobys_restore_collision_except(player);
    hit = coll_test_sphere(pos, 0x1000, moby, NULL, 4.0f);
    player_mobys_clear_collision();
    moby_damage_queue_list(moby, vars->impact, sphere_hit_mobys, hit, moby->parent, vars->flags, 3, 3, vars->f24, vars->damage, 2.0f,
                      2.0f);
    up = gravity_get_direction(vars->impact, 1);
    *(&forward) = moby->basis[0];
    if (moby->parent->classId == 0x2064) {
        sound_play_class_on_moby_pal(0xB, 0, moby, 0x2064);
    }
    if (vars->color == -1) {
        explosion_spawn(vars->impact, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 2, 0.55f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800,
                      0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0,
                      0, *(vu0_q *)D_00222C50);
    } else {
        s32 full = missile_colors[vars->color];
        s32 c2 = color_mix_pal(full, 0x808080, 0.2f);
        s32 c4 = color_mix_pal(missile_colors[vars->color], 0x808080, 0.4f);
        s32 c6 = color_mix_pal(missile_colors[vars->color], 0x808080, 0.6f);
        s32 c8 = color_mix_pal(missile_colors[vars->color], 0x808080, 0.8f);

        explosion_spawn(vars->impact, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.55f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0,
                      c4, c2, c8, full, c6, c6, c6 | 0x7F000000, 0, 0, 0, 0, 0, *(vu0_q *)D_00222C50);
    }
    trail = shot_trail_effect_defaults;
    trail.f38 = rand_range_pal(0.4f, 1.0f);
    trail.f34 = 1.0f;
    trail.f74 = 1.4f;
    trail.normal = up;
    trail.f30 = 10.0f;
    trail.f42 = 0x23;
    trail.f40 = 0x2D;
    trail.f70 = 2;
    trail.f4C = 0.45f;
    trail.f48 = 0x28;
    trail.f3E = 0xA;
    trail.f4A = 0xF;
    trail.f3C = 0xF;
    trail.f50 = 2.0f;
    if (vars->color == -1) {
        trail.f60 = 0x807F1010;
        trail.f64 = 0x80FF4040;
        trail.f68 = 0x80FF3030;
    } else {
        u32 c = color_mix_pal(missile_colors[vars->color], 0x808080, 0.3f) | 0x7F000000;

        trail.f60 = c;
        trail.f68 = c;
        trail.f64 = c;
    }
    trail.position = vars->impact;
    shatter_explosion_spawn_simple(&trail, 5);
    count = rand_int_pal(3, 7);
    for (i = 0; i < count; i++) {
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = vu0_scale_xyz(forward, vu0_lit_x(0.004000000655651093f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(rand_range_pal(3.0f, 7.0f) * 0.020000001f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(rand_range_pal(5.0f, -5.0f) * 0.020000001f));
        velocity = vu0_scale_xyz(up, vu0_lit_x(0.10000000894069672f));
        mode = rand_below_pal(3) ? 0 : 2;
        piece = func_00414308(&vars->impact, &velocity, rand_int_pal(0x64, 0x7D), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= rand_range_pal(0.75f, 1.25f);
        }
    }
}
