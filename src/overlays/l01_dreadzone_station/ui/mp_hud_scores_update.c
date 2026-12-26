#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_00512748(void *arg0);
extern s32 match_get_player_score();
extern void func_L00_00658710();
extern void func_L00_006587F8();

typedef struct {
    u8 pad0[0xFA];
    u8 player_team[10];
    u8 client_indices[10];
    u8 pad1[0x9B];
    u8 game_mode;
} MatchSetup;

typedef struct {
    u8 pad0[0x19];
    u8 f19;
    u8 f1A;
    u8 pad1[2];
    u8 f1D;
    u8 pad2[4];
    s8 f22;
    u8 pad3[0x0F];
    s8 f32;
} MatchRules;

typedef struct {
    s32 time_limit;
    s32 start_time;
    u8 pad[0x4C4];
    f32 points[10];
} MatchClock;

typedef struct {
    u8 f0;
    u8 pad[15];
} S16;

typedef struct {
    S16 a[10];
    u8 b[10];
} S172963;

extern MatchSetup *match_setup;
extern MatchRules *match_rules;
extern MatchClock match_state;
extern s32 level_game_time[];
extern S172963 D_00172963;
extern u8 *hero_pointers[];
extern u8 mp_hud_player_scores[];

/* Passes the match time left to the display, then a score for each team or player slot, taken
   from stored points or `match_get_player_score` depending on the game mode. */
void mp_hud_scores_update(void) {
    u8 game_mode;
    s32 time_left;
    s32 time_limit;

    time_limit = match_state.time_limit;
    game_mode = match_setup->game_mode;
    if (time_limit == -1) {
        func_L00_006587F8(-1);
    } else {
        time_left = time_limit - (level_game_time[0] - match_state.start_time);
        func_L00_006587F8(time_left > -1 ? time_left : 0);
    }

    if (match_rules->f1D != 0 || game_mode == 3) {
        if (match_rules->f22 != 0) {
            S172963 *g = &D_00172963;
            s32 i;
            s32 j;
            for (i = 0; i < 10; i++) {
                f32 sum = 0.0f;
                for (j = 0; j < 10; j++) {
                    if ((match_setup->client_indices[j] != 0xFF && match_setup->player_team[j] == i) ||
                        (g->a[j].f0 != 0 && D_00172963.b[j] == i)) {
                        sum += match_state.points[j];
                    }
                }
                func_L00_00658710(i, (s32)sum);
            }
        } else {
            s32 j;
            for (j = 0; j < 10; j++) {
                if (match_setup->client_indices[j] != 0xFF && hero_pointers[j] != 0) {
                    func_L00_00658710(*(s32 *)(hero_pointers[j] + 0x2F14), (s32)match_state.points[j]);
                }
            }
        }
    } else if (match_rules->f19 != 0 || game_mode == 2 || game_mode == 4) {
        if (match_rules->f22 != 0 && match_rules->f32 == 0) {
            S172963 *g = &D_00172963;
            s32 i;
            s32 j;
            for (i = 0; i < 10; i++) {
                s32 total = 0;
                for (j = 0; j < 10; j++) {
                    if ((match_setup->client_indices[j] != 0xFF && match_setup->player_team[j] == i) ||
                        (g->a[j].f0 != 0 && D_00172963.b[j] == i)) {
                        total += match_get_player_score(j);
                    }
                }
                func_L00_00658710(i, total);
            }
        } else {
            s32 j;
            for (j = 0; j < 10; j++) {
                if (match_setup->client_indices[j] != 0xFF && hero_pointers[j] != 0) {
                    func_L00_00658710(func_00512748(hero_pointers[j]), match_get_player_score(j));
                }
            }
        }
    } else if (match_rules->f1A != 0 || game_mode == 1) {
        s32 j;
        for (j = 0; j < 10; j++) {
            func_L00_00658710(j, mp_hud_player_scores[j]);
        }
    }
}
