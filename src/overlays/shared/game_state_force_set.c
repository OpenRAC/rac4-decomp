#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 D_0021E6A0;
extern s32 queued_game_state;
extern s32 game_state;
extern s32 D_0021EBB0;
s32 D_0021EBB4 = 0;

/* Sets D_0021E6A0 and `game_state` to a, `queued_game_state` to -2, and clears D_0021EBB4 and D_0021EBB0. */
void game_state_force_set(s32 a) {
    game_state = a;
    queued_game_state = -2;
    D_0021E6A0 = a;
    D_0021EBB4 = 0;
    D_0021EBB0 = 0;
}
