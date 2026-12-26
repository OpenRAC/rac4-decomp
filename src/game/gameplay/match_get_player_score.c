#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1A9];
    u8 mode;
} Rules;

typedef struct {
    u8 pad0[0x418];
    s16 kills[20];
    s16 suicides[60];
    u8 x4B8[20];
    f32 shown_hill_time[40];
    s16 mode0_score[1];
} MatchStats;

extern Rules *match_setup;
extern MatchStats match_stats_short;

/* Returns a player's score: a plain counter in mode 0; else kills minus suicides (ignored in
   mode 3) plus ten per point of one counter plus the held time. */
s32 match_get_player_score(s32 player) {
    s32 mode = match_setup->mode;
    s32 score;

    if (mode != 0) {
        score = match_stats_short.kills[player] - match_stats_short.suicides[player];
        if (mode == 3) {
            score = 0;
        }
        return score + match_stats_short.x4B8[player] * 10 + (s32)match_stats_short.shown_hill_time[player];
    }
    return match_stats_short.mode0_score[player];
}
