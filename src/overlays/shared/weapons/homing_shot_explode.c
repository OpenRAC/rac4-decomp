/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q position;
    u8 p10[0x10];
    vu0_q direction;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    u8 p44[4];
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    u8 p54[0xC];
    u32 color;
    u32 f64;
    u32 f68;
    u8 p6C[4];
    s16 f70;
    u8 p72[2];
    f32 f74;
    u8 p78[8];
} Trail;

typedef struct {
    u8 p0[0x10];
    vu0_q position;
    u8 p20[0x31 - 0x20];
    u8 f31;
    u8 p32[2];
    u16 mode_flags;
    u8 p36[0x98 - 0x36];
    s32 collision;
    u8 p9C[0xBC - 0x9C];
    u16 class_id;
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 team;
    s32 f10;
    f32 damage;
} HomingShotPvars;

typedef struct {
    vu0_q direction;
    Moby *moby;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 cls;
    f32 damage;
    s32 f20;
} DamageRecord;

typedef struct {
    u8 p0[0x2F14];
    s32 team;
} Player;

extern struct {
    u8 p0[6];
    u8 f6;
    u8 p7;
} cheat_values;
extern s32 is_multiplayer[2];
extern s32 zero_vector[2];
extern Player *hero_list[];
extern s32 hover_ship_team_colors[];
extern Trail homing_shot_debris_template;
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, DamageRecord *, f32);
extern void player_mobys_clear_collision(void);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern u32 color_mix(u32, u32, f32);
extern f32 rand_range(f32, f32);
extern s32 shatter_explosion_spawn_simple(Trail *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Damages everything near a place. */
static __inline__ void strike(vu0_q *place, Moby *moby, DamageRecord *record) {
    coll_test_sphere(place, 0x1000, moby, record, 0.75f);
}

/* Explodes a shot: spawns the flash and trail pieces in its team color, damages what is near and
   hides it. */
s32 homing_shot_explode(Moby *moby, HomingShotPvars *vars) {
    f32 damage;
    vu0_q direction;

    sound_play_moby(2, 0, moby);
    damage = vars->damage;
    if (vars->team == -1) {
        explosion_spawn(moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.75f, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0, 0,
                      0x7F1010, 0x600000, 0xFF4040, 0xFF0000, 0xFF0000, 0xFF3030, 0x7FFF6060, 0x28FF0000, 0xFF3030, 0, 0, 0,
                      *(vu0_q *)zero_vector);
    } else {
        u32 team_color = hover_ship_team_colors[vars->team];
        u32 c2 = color_mix(team_color, 0x808080, 0.2f);
        u32 c4 = color_mix(hover_ship_team_colors[vars->team], 0x808080, 0.4f);
        u32 c6 = color_mix(hover_ship_team_colors[vars->team], 0x808080, 0.6f);
        u32 c8 = color_mix(hover_ship_team_colors[vars->team], 0x808080, 0.8f);

        explosion_spawn(moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.75f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0,
                      c4, c2, c8, team_color, c6, c6, c6 | 0x7F000000, 0, 0, 0, 0, 0, *(vu0_q *)zero_vector);
    }
    direction = gravity_get_direction(moby->position, 1);
    {
        {
            Trail debris = homing_shot_debris_template;

            debris.f38 = rand_range(0.4f, 1.0f);
            debris.f34 = 1.0f;
            debris.f74 = 1.4f;
            debris.direction = direction;
            debris.f30 = 10.0f;
            debris.f42 = 0x23;
            debris.f40 = 0x2D;
            debris.f70 = 2;
            debris.f4C = 0.45f;
            debris.f48 = 0x28;
            debris.f3E = 0xA;
            debris.f4A = 0xF;
            debris.f3C = 0xF;
            debris.f50 = 2.0f;
            if (vars->team == -1) {
                debris.color = 0x807F1010;
                debris.f64 = 0x80FF4040;
                debris.f68 = 0x80FF3030;
            } else {
                u32 color = color_mix(hover_ship_team_colors[vars->team], 0x808080, 0.3f) | 0x7F000000;

                debris.color = color;
                debris.f68 = color;
                debris.f64 = color;
            }
            debris.position = moby->position;
            shatter_explosion_spawn_simple(&debris, 5);
        }
    }
    {
        {
            DamageRecord record;
            s32 id;

            record.moby = moby;
            record.flags = 0x80800;
            if (is_multiplayer[0] == 1) {
                record.flags = 0x80801;
            } else if (cheat_values.f6 != 0) {
                record.flags = 0x80C00;
            }
            record.damage = damage;
            record.f20 = 1;
            record.direction = *(vu0_q *)zero_vector;
            record.direction = unit_of(record.direction);
            record.direction = vu0_set_w(record.direction, vu0_w_bits(0x45AFDF66));
            record.f18 = 3;
            record.f19 = 3;
            record.cls = moby->class_id;
            id = vars->f8;
            if (id >= 0 && hero_list[id] != 0) {
                id = hero_list[id]->team;
            } else {
                id = -1;
            }
            player_mobys_restore_collision_except(id);
            strike(&moby->position, moby, &record);
        }
    }
    player_mobys_clear_collision();
    vars->f0 = 0x1E;
    moby->f31 = 0;
    moby->collision = 0;
    moby->mode_flags |= 1;
    return 1;
}
