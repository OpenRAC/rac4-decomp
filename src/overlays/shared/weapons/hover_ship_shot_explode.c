#include "pal/effect_0041B550.h"
#include "pal/l05_00363038.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

typedef struct Trail {
    PalEffectQuad x0;
    u8 _p10[0x10];
    PalEffectQuad x20;
    f32 x30;
    f32 x34;
    f32 x38;
    s16 x3C;
    s16 x3E;
    s16 x40;
    s16 x42;
    u8 _p44[0x4];
    s16 x48;
    s16 x4A;
    f32 x4C;
    f32 x50;
    u8 _p54[0xC];
    u32 x60;
    u32 x64;
    u32 x68;
    u8 _p6C[0x4];
    s16 x70;
    u8 _p72[0x2];
    f32 x74;
    u8 _p78[0x8];
} Trail;

extern s32 hover_ship_team_colors[];
extern u8 coll_sphere_hits_l05[];
extern s32 zero_vector_l05[2];
extern Trail homing_shot_debris_template;

extern void player_mobys_restore_collision_except(s32 owner_id);
extern s32 coll_test_sphere(PalEffectQuad *, s32, u8 *, PalEffectQuad *, f32);
extern void player_mobys_clear_collision(void);
extern void moby_damage_queue_list(s32, PalEffectQuad, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern PalEffectQuad gravity_get_direction(PalEffectQuad, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern u32 color_mix(u32, u32, f32);
extern f32 rand_range(f32, f32);
extern void shatter_explosion_spawn_simple(Trail *, s32);

/* Explodes a shot: damages what is within 4 units (ignoring its shooter's id), plays a sound and
   spawns an explosion and sparks in the shot's team color. */
void hover_ship_shot_explode(u8 *moby) {
    u8 *vars;
    PalEffectQuad *position;
    s32 owner_id;
    s32 r;
    PalEffectQuad dir;
    u32 c0;
    u32 c2;
    u32 c4;
    u32 c6;
    u32 c8;
    u32 c;
    Trail trail;

    vars = *(u8 **)(moby + 0xAC);
    position = (PalEffectQuad *)(vars + 0x10);
    owner_id = *(s32 *)(vars + 0x20);
    if (owner_id >= 0 && hero_list[owner_id] != NULL) {
        owner_id = *(s32 *)(hero_list[owner_id] + 0x2F14);
    } else {
        owner_id = -1;
    }
    player_mobys_restore_collision_except(owner_id);
    r = coll_test_sphere(position, 0x1000, moby, NULL, 4.0f);
    player_mobys_clear_collision();
    moby_damage_queue_list((s32)moby, *(PalEffectQuad *)(vars + 0x10), coll_sphere_hits_l05, r, *(s32 *)(moby + 0xB8),
                      *(s32 *)(vars + 0x28), 3, 2, *(s32 *)(vars + 0x24), *(f32 *)(vars + 0x2C), 2.0f, 2.0f);
    dir = gravity_get_direction(*(PalEffectQuad *)(vars + 0x10), 1);
    sound_play_moby(0, 0, moby);
    if (*(s32 *)(vars + 0x38) == -1) {
        explosion_spawn(*(PalEffectQuad *)(vars + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.55f, 0.0f, 0.0f,
                      0.0f, 0, 1, 0, 0, 0, 0, 0, 0, 0x7F1010, 0x600000, 0xFF4040, 0xFF0000, 0xFF0000, 0xFF3030,
                      0x7FFF6060, 0x28FF0000, 0xFF3030, 0, 0, 0, *(PalEffectQuad *)zero_vector_l05);
    } else {
        c0 = hover_ship_team_colors[*(s32 *)(vars + 0x38)];
        c2 = color_mix(c0, 0x808080, 0.2f);
        c4 = color_mix(hover_ship_team_colors[*(s32 *)(vars + 0x38)], 0x808080, 0.4f);
        c6 = color_mix(hover_ship_team_colors[*(s32 *)(vars + 0x38)], 0x808080, 0.6f);
        c8 = color_mix(hover_ship_team_colors[*(s32 *)(vars + 0x38)], 0x808080, 0.8f);
        explosion_spawn(*(PalEffectQuad *)(vars + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.55f, 0.0f, 0.0f,
                      0.0f, 0, 0, 0, 0, 0, 0, 0, 0, c4, c2, c8, c0, c6, c6, c6 | 0x7F000000, 0, 0, 0, 0, 0,
                      *(PalEffectQuad *)zero_vector_l05);
    }
    trail = homing_shot_debris_template;
    trail.x38 = rand_range(0.4f, 1.0f);
    trail.x34 = 1.0f;
    trail.x74 = 1.4f;
    trail.x20 = dir;
    trail.x30 = 10.0f;
    trail.x42 = 0x23;
    trail.x40 = 0x2D;
    trail.x70 = 2;
    trail.x4C = 0.45f;
    trail.x48 = 0x28;
    trail.x3E = 0xA;
    trail.x4A = 0xF;
    trail.x3C = 0xF;
    trail.x50 = 2.0f;
    if (*(s32 *)(vars + 0x38) == -1) {
        trail.x60 = 0x807F1010;
        trail.x64 = 0x80FF4040;
        trail.x68 = 0x80FF3030;
    } else {
        c = color_mix(hover_ship_team_colors[*(s32 *)(vars + 0x38)], 0x808080, 0.3f) | 0x7F000000;
        trail.x60 = c;
        trail.x68 = c;
        trail.x64 = c;
    }
    trail.x0 = *(PalEffectQuad *)(vars + 0x10);
    shatter_explosion_spawn_simple(&trail, 5);
}
