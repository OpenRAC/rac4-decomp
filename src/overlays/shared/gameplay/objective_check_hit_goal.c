#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2E20];
    f32 health;
} Hero;

typedef struct {
    u8 pad0[0x20];
    u8 moby_state;
    u8 pad21[0xBC - 0x21];
    s16 class_id;
    u8 padBE[0x100 - 0xBE];
} Target;

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Health;

typedef struct {
    u8 pad0[4];
    s32 hit_count;
    f32 min_health_p1;
    f32 min_health_p2;
    u8 pad10[4];
    s32 required_hits;
    u8 pad18[4];
    s32 target_index;
    s16 time_window;
    u8 f22;
    u8 pad23[2];
    u8 players_needed;
    u8 teams_needed;
    u8 f27;
    u8 pad28[3];
    u8 f2B;
    u8 f2C;
    u8 health_limit_enabled;
    s16 f2E;
    u8 pad30[0x84 - 0x30];
    s32 player_mask;
    s32 team_mask;
    u8 pad8C[0x98 - 0x8C];
    u8 f98;
    u8 pad99[7];
    s32 hit_frames[64];
    s32 hit_keys[64];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

extern Target *moby_array;
extern struct {
    s32 v;
} game_frame_count;

extern Hero *local_hero_get(s32);
extern Health *moby_get_damage_vars(Target *);
extern s32 moby_is_dead_or_excluded(Target *);

/* Whether a counter of hits has what it waits for: enough hits, in all, within a time, by one player or by different ones, or the
 * end of one target. A hero whose health falls too low clears its record. */
s32 objective_check_hit_goal(Moby *moby) {
    Vars *vars = moby->pvars;

    if (vars->f98 != 0) {
        return 0;
    }
    if (vars->health_limit_enabled != 0 && (local_hero_get(0)->health < vars->min_health_p1 || local_hero_get(1)->health < vars->min_health_p2)) {
        s32 i;

        vars->hit_count = 0;
        for (i = 0; i < 64; i++) {
            vars->hit_frames[i] = -1;
        }
        return 0;
    }
    if (vars->teams_needed != 0 && vars->time_window == 0) {
        s32 n = 0;
        s32 i;

        for (i = 1; i < 9; i++) {
            n += (vars->team_mask >> i) & 1;
        }
        if (n < vars->teams_needed) {
            return 0;
        }
    }
    if (vars->players_needed != 0 && vars->time_window == 0) {
        s32 n = 0;
        s32 i;

        for (i = 1; i < 20; i++) {
            n += (vars->player_mask >> i) & 1;
        }
        if (n < vars->players_needed) {
            return 0;
        }
    }
    if (vars->time_window != 0) {
        s32 players, teams, i;

        vars->hit_count = 0;
        for (i = 0; i < 64; i++) {
            if (vars->hit_frames[i] != -1) {
                if ((s32)(vars->time_window * 60.0f) < game_frame_count.v - vars->hit_frames[i]) {
                    vars->hit_frames[i] = -1;
                    vars->hit_keys[i] = 0;
                } else {
                    vars->hit_count++;
                }
            }
        }
        players = 0;
        teams = 0;
        if (vars->players_needed != 0) {
            s32 j;

            vars->player_mask = 0;
            for (j = 0; j < 64; j++) {
                if (vars->hit_keys[j] != 0) {
                    players += ((vars->player_mask >> vars->hit_keys[j]) ^ 1) & 1;
                    vars->player_mask |= 1 << vars->hit_keys[j];
                }
            }
        } else if (vars->teams_needed != 0) {
            s32 j;

            vars->team_mask = 0;
            for (j = 0; j < 64; j++) {
                if (vars->hit_keys[j] != 0) {
                    teams += ((vars->team_mask >> vars->hit_keys[j]) ^ 1) & 1;
                    vars->team_mask |= 1 << vars->hit_keys[j];
                }
            }
        }
        if (vars->hit_count >= vars->required_hits && players >= vars->players_needed && teams >= vars->teams_needed) {
            return 1;
        }
    } else if (vars->f2B != 0) {
        s32 i;

        vars->hit_count = 0;
        for (i = 0; i < 64; i++) {
            if (vars->hit_frames[i] != -1) {
                if (game_frame_count.v - vars->hit_frames[i] >= 16) {
                    vars->hit_frames[i] = -1;
                } else {
                    vars->hit_count++;
                }
            }
        }
        if (vars->hit_count >= vars->required_hits) {
            return 1;
        }
    } else if (vars->f27 != 0 && vars->f2C == 0) {
        s32 most = 0;
        s32 i;

        for (i = 0; i < 20; i++) {
            if (most < vars->hit_frames[i]) {
                most = vars->hit_frames[i];
            }
        }
        if (most >= vars->required_hits) {
            return 1;
        }
    } else if (vars->target_index != -1) {
        if (vars->f22 != 0) {
            Health *health = moby_get_damage_vars(&moby_array[vars->target_index]);

            if (health != 0 && health->f46 != 0 && health->f46 != 0xFF && health->f46 != vars->f22) {
                vars->f98 = 1;
                return 0;
            }
        }
        if (vars->hit_count != 0) {
            return 1;
        }
        if (moby_is_dead_or_excluded(&moby_array[vars->target_index]) != 0) {
            return 1;
        }
        if (moby_array[vars->target_index].class_id == 0x20B5 && moby_array[vars->target_index].moby_state == 3) {
            return 1;
        }
    } else if (vars->f2E != 0) {
        if (vars->hit_count >= vars->f2E) {
            return 1;
        }
    } else if (vars->hit_count >= vars->required_hits) {
        return 1;
    }
    return 0;
}
