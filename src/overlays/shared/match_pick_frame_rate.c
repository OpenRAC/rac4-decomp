#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x160A];
    s16 limit;
    s16 perPlayer;
    s16 perPlayerSingle;
    s16 pad1610;
    s16 common[9];
    s16 option[4];
    s16 stage[12];
    s16 mode[4];
} Costs;

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    u8 pad4[0x38];
    s32 f3C;
} MatchRules;

typedef struct {
    u8 pad0[0x1A8];
    u8 f1A8;
    u8 game_mode;
} MatchSetup;

extern MatchSetup *match_setup;
extern MatchRules *match_rules;
extern s32 *hero_count_ptr;
extern s32 current_level;
extern Costs online_session_state;
s32 target_frame_rate = 60;

/* Adds up what the current game settings cost and picks the frame time: 30 when the sum is over the limit, else 60. */
void match_pick_frame_rate(void) {
    s32 count = match_setup->f1A8;
    s32 mode = match_setup->game_mode;
    s32 cost = count * online_session_state.perPlayer;
    s32 i;

    cost += online_session_state.mode[mode];
    if (mode == 0) {
        cost += count * online_session_state.perPlayerSingle;
    }
    for (i = 0; i < 9; i++) {
        if (match_rules->f3C & 1) {
            cost += online_session_state.common[i];
        }
    }
    if (match_rules->f2) {
        cost += online_session_state.option[0];
    }
    if (match_rules->f0) {
        cost += online_session_state.option[1];
    }
    if (match_rules->f1) {
        cost += online_session_state.option[2];
    }
    if (match_rules->f3) {
        cost += online_session_state.option[3];
    }
    if (current_level >= 41 && current_level < 60) {
        cost += online_session_state.stage[current_level - 40];
    }
    if (cost > online_session_state.limit || *hero_count_ptr >= 2) {
        target_frame_rate = 30;
    } else {
        target_frame_rate = 60;
    }
}
