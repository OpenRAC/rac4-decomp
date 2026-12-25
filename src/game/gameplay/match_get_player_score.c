#include "common.h"
#include "names/game.h"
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
    f32 x4CC[40];
    s16 x56C[1];
} Scores;

extern Rules *match_setup;
extern Scores D_354630;

/* Returns a player's score: a plain counter in mode 0; else kills minus suicides (ignored in
   mode 3) plus ten per point of one counter plus the held time. */
s32 match_get_player_score(s32 player) {
    s32 mode = match_setup->mode;
    s32 score;

    if (mode != 0) {
        score = D_354630.kills[player] - D_354630.suicides[player];
        if (mode == 3) {
            score = 0;
        }
        return score + D_354630.x4B8[player] * 10 + (s32)D_354630.x4CC[player];
    }
    return D_354630.x56C[player];
}
