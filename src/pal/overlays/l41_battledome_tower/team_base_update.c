/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0xC];
    f32 fC;
    s16 f10, team, f14, f16;
} Part;

typedef struct {
    u8 team, f1;
    u8 pad2[0xE];
    Moby *f10, *f14;
    s32 f18;
    u8 pulse_color[1];
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_data;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u16 mode_flags;
    u8 pad36[0x62];
    s32 collision, f9C;
    u8 padA0[0xC];
    void *pvars;
};

typedef struct {
    u8 pad0[0x2F14];
    s32 team;
} Player;

typedef struct {
    s32 f0, f4;
} Pair;

extern s32 game_frame_count;
extern u8 *match_rules;
extern Player *hero_list_full[];
extern Pair team_colors[];

extern void moby_delete_pal(Moby *);
extern Moby *team_base_spawn(vu0_q, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, f32, f32, s32);
extern Moby *moby_spawn_pal(s32, s32);
extern void moby_copy_placement(void *, void *);
extern void fill_words(void *, s32, s32);
extern void sound_stop_moby_voices(Moby *, s32);
extern void font_get_line_metrics_level(Moby *, s32, s32);
extern void pad_store_pulse_color(void *, void *, s32, s32, f32);
extern void team_base_update_assembly(Moby *);

/* Says whether a team is played, or stands against the only team that is. */
static __inline__ s32 team_needed(Vars *vars) {
    s32 needed = 0;
    s32 teams = 0;
    s32 last = 10;
    u8 seen[10];
    s32 i;
    Player *player;

    fill_words(seen, 0, 10);
    player = hero_list_full[0];
    for (i = 0; i < 10; player = hero_list_full[++i]) {
        if (player != NULL) {
            if (player->team == vars->team) {
                needed = 1;
                break;
            }
            if (!seen[player->team]) {
                teams++;
            }
            seen[player->team] = 1;
            last = player->team;
        }
    }
    if (!needed && teams < 2) {
        switch (last) {
        case 0:
            if (vars->team == 1) {
                needed = 1;
            }
            break;
        case 1:
            if (vars->team == 0) {
                needed = 1;
            }
            break;
        case 2:
            if (vars->team == 3) {
                needed = 1;
            }
            break;
        case 3:
            if (vars->team == 2) {
                needed = 1;
            }
            break;
        }
    }
    return needed;
}

/* Runs a team's base object: places it on the ground with its two parts, and removes all three when its team is not in the game. */
void team_base_update(Moby *moby) {
    Vars *vars = moby->pvars;

    if (moby->state == 0) {
        vu0_q position = moby->position;
        s32 team = vars->team;
        s32 count = vars->f1 != 0;
        s32 had;
        f32 height;

        moby_delete_pal(moby);
        if (match_rules[0x12] == 0) {
            return;
        }
        moby = team_base_spawn(position, team, count);
        vars = moby->pvars;
        vars->f10 = NULL;
        vars->f14 = NULL;
        vars->f18 = 0;
        moby->f30 = 0xFF;
        had = moby->collision != 0;
        moby->collision = 0;
        moby->f9C |= 1;
        height = collision_ground_height(moby->position, 0, 1.0f, 32.0f, 0) + 0.15f;
        moby->position = vu0_set_z(moby->position, vu0_float_x(height));
        if (had) {
            moby->collision = moby->class_data->collision;
        }
        if (vars->f1) {
            vars->f10 = moby_spawn_pal(0xE49, 0x30);
            if (vars->f10 != NULL) {
                Part *part;

                vars->f10->position = moby->position;
                vars->f10->f30 = 0xFF;
                part = vars->f10->pvars;
                if (part != NULL) {
                    part->f10 = vars->team;
                    part->team = vars->team;
                    part->fC = 1.0f;
                }
            }
        }
        vars->f14 = moby_spawn_pal(0x20BB, 0x80);
        if (vars->f14 != NULL) {
            moby_copy_placement(vars->f14, moby);
        }
        moby->mode_flags &= ~0x40;
        moby->state++;
        return;
    }
    if ((game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF) && !team_needed(vars)) {
        if (vars->f10 != NULL) {
            Part *part = vars->f10->pvars;

            if (part != NULL) {
                part->f16 = 1;
            }
            vars->f10->mode_flags |= 0x41;
            vars->f10->mode_flags &= ~0x1000;
            vars->f10->collision = 0;
            sound_stop_moby_voices(vars->f10, 1);
        }
        if (vars->f14 != NULL) {
            vars->f14->mode_flags |= 0x41;
            vars->f14->mode_flags &= ~0x1000;
            vars->f14->collision = 0;
            sound_stop_moby_voices(vars->f14, 1);
        }
        moby->mode_flags |= 0x41;
        moby->mode_flags &= ~0x1000;
        moby->collision = 0;
        sound_stop_moby_voices(moby, 1);
        moby_delete_pal(moby);
        return;
    }
    font_get_line_metrics_level(moby, 0x13, vars->team == 10 ? -1 : vars->team);
    pad_store_pulse_color(moby, vars->pulse_color, team_colors[vars->team].f0, team_colors[vars->team].f4, 0.12566371f);
    team_base_update_assembly(moby);
}
