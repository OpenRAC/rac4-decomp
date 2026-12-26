#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 dpad_hud_states_short_view[];
#define D_3092A0 (D_3092A0_[0])

/* Sets a player's d-pad panel to state 2, which fades it out and then removes it. */
void dpad_hud_close(s32 player) {
    *(s32 *)((u8 *)&dpad_hud_states_short + (player * 0x64)) = 2;
}
