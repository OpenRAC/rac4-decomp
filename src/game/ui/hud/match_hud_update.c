#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 time_limit;
    s32 start_time;
    u8 pad8[0x4CC - 0x8];
    f32 player_scores[10];
    u8 pad4F4[0x64C - 0x4F4];
    u8 f64C[10];
} MatchStats;

typedef struct {
    u8 pad0[0xFA];
    u8 player_teams[10];
    u8 player_slots[10];
    u8 pad10E[0x1A9 - 0x10E];
    u8 game_mode;
} MatchSetup;

typedef struct {
    u8 pad0[0x19];
    u8 f19;
    u8 f1A;
    u8 pad1B[2];
    u8 f1D;
    u8 pad1E[4];
    s8 f22;
    u8 pad23[0xF];
    s8 f32;
} MatchRules;

typedef struct {
    u8 f0;
    u8 pad1[0xF];
} Sub172963;

typedef struct {
    u8 pad0[3];
    Sub172963 items[10];
    u8 teams[10];
} Extra547670;

typedef struct {
    u8 pad0[0x2F14];
    s32 f2F14;
} Player547670;

extern MatchStats match_stats;
extern MatchSetup *match_setup;
extern MatchRules *match_rules;
extern s32 level_game_time[];
extern Extra547670 D_00172960;
extern Player547670 *hero_list[];

extern void ui_ranked_list_set_time_left_forward(s32);
extern void ui_ranked_list_set_score_forward(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Player547670 *);

/* Sends the match overlays the time left and the current score of each team or player for the
   mode in force. */
void match_hud_update(void) {
    u8 mode = match_setup->game_mode;

    if (match_stats.time_limit == -1) {
        ui_ranked_list_set_time_left_forward(-1);
    } else {
        s32 time_left = match_stats.time_limit - (level_game_time[0] - match_stats.start_time);
        if (time_left < 0) {
            time_left = 0;
        }
        ui_ranked_list_set_time_left_forward(time_left);
    }

    if (match_rules->f1D != 0 || mode == 3) {
        if (match_rules->f22 != 0) {
            s32 i;
            for (i = 0; i < 10; i++) {
                f32 sum = 0.0f;
                s32 j;
                for (j = 0; j < 10; j++) {
                    if ((match_setup->player_slots[j] != 0xFF && match_setup->player_teams[j] == i) ||
                        (D_00172960.items[j].f0 != 0 && D_00172960.teams[j] == i)) {
                        sum += match_stats.player_scores[j];
                    }
                }
                ui_ranked_list_set_score_forward(i, (s32)sum);
            }
        } else {
            s32 i;
            for (i = 0; i < 10; i++) {
                if (match_setup->player_slots[i] != 0xFF && hero_list[i] != NULL) {
                    ui_ranked_list_set_score_forward(hero_list[i]->f2F14, (s32)match_stats.player_scores[i]);
                }
            }
        }
    } else if (match_rules->f19 != 0 || mode == 2 || mode == 4) {
        if (match_rules->f22 != 0 && match_rules->f32 == 0) {
            s32 i;
            for (i = 0; i < 10; i++) {
                s32 sum = 0;
                s32 j;
                for (j = 0; j < 10; j++) {
                    if ((match_setup->player_slots[j] != 0xFF && match_setup->player_teams[j] == i) ||
                        (D_00172960.items[j].f0 != 0 && D_00172960.teams[j] == i)) {
                        sum += match_get_player_score(j);
                    }
                }
                ui_ranked_list_set_score_forward(i, sum);
            }
        } else {
            s32 i;
            for (i = 0; i < 10; i++) {
                if (match_setup->player_slots[i] != 0xFF && hero_list[i] != NULL) {
                    ui_ranked_list_set_score_forward(func_00512748(hero_list[i]), match_get_player_score(i));
                }
            }
        }
    } else if (match_rules->f1A != 0 || mode == 1) {
        s32 i;
        for (i = 0; i < 10; i++) {
            ui_ranked_list_set_score_forward(i, match_stats.f64C[i]);
        }
    }
}
