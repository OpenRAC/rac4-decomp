/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern s32 game_difficulty;

typedef struct DamageVars {
    f32 health;
    s32 base_health;
    u8 f8;
    u8 f9;
} DamageVars;

typedef struct Vehicle {
    u8 pad0[0x2B0];
    void *moby;
    u8 pad2B4[0x318 - 0x2B4];
    f32 f318;
    f32 f31C;
    u8 pad320[0x338 - 0x320];
    f32 f338;
} Vehicle;

extern void *moby_get_damage_vars(void *);
extern s32 game_is_challenge_mode(void);
extern s32 multiplayer_match_mode;
extern s32 challenge_fail_count;
extern s32 current_level;
extern f32 level_damage_scales[];
extern f32 vehicle_stats_level_multipliers[];
extern f32 vehicle_damage_difficulty_multipliers[][5];
extern f32 difficulty_scaling_table[][9];

/* Stores v divided by float 2 of the difficulty entry and multiplied by the first float of the next entry. */
static inline void func_L01_006B2358_scale(f32 *dst, f32 v)
{
    f32 from = difficulty_scaling_table[game_difficulty][2];
    f32 to = difficulty_scaling_table[game_difficulty][9];

    *dst = v / from * to;
}

/* Clamps a level index to the last table row. */
static inline s32 func_L01_006B2358_row(s32 n)
{
    return n < 10 ? n : 9;
}

/* Sets an object's stats from the given values, scaled by the difficulty tables. */
void vehicle_stats_init(Vehicle *enemy, f32 health, f32 value_b, f32 value_c)
{
    DamageVars *damage_vars = moby_get_damage_vars(enemy->moby);

    if (multiplayer_match_mode == 1) {
        damage_vars->base_health = (s32)health;
        damage_vars->health = health;
        enemy->f318 = value_b;
        enemy->f31C = value_c;
        enemy->f338 = 1.0f;
        return;
    }
    if (damage_vars->base_health >= 2) {
        damage_vars->health = (f32)damage_vars->base_health;
    } else {
        damage_vars->health = health;
        if (game_is_challenge_mode() != 0) {
            damage_vars->health *= level_damage_scales[(current_level - 1) % 20];
        }
        damage_vars->base_health = (s32)damage_vars->health;
    }
    damage_vars->base_health = (s32)((f32)damage_vars->base_health * vehicle_damage_difficulty_multipliers[func_L01_006B2358_row(challenge_fail_count)][game_difficulty]);
    if (damage_vars->f8 >= 2) {
        enemy->f318 = (f32)damage_vars->f8;
    } else {
        enemy->f318 = value_b;
        if (game_is_challenge_mode() != 0) {
            enemy->f318 *= vehicle_stats_level_multipliers[(current_level - 1) % 20];
        }
    }
    if (damage_vars->f9 >= 2) {
        enemy->f31C = (f32)damage_vars->f9;
    } else {
        enemy->f31C = value_c;
        if (game_is_challenge_mode() != 0) {
            enemy->f318 *= vehicle_stats_level_multipliers[(current_level - 1) % 20];
        }
    }
    func_L01_006B2358_scale(&enemy->f318, enemy->f318);
    func_L01_006B2358_scale(&enemy->f31C, enemy->f31C);
    func_L01_006B2358_scale(&enemy->f338, 1.0f);
    if (game_is_challenge_mode() != 0) {
        enemy->f338 *= vehicle_stats_level_multipliers[(current_level - 1) % 20];
    }
}
