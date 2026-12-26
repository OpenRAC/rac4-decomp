#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern u8 *squad_get(void);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s16 D_0024AD4C[];
extern s32 game_frame_count;

// Poll the selection inputs and record accepted changes on alternate ticks.
void func_L01_0050BF28(u8 *arg)
{
    u8 *state = *(u8 **)(arg + 0xAC);
    u8 *input = squad_get();
    s32 selection;
    s32 message;

    if (multiplayer_match_mode || coop_campaign_active || !input[3] || D_0024AD4C[0]) {
        return;
    }
    if ((++*(s32 *)(state + 0x820) & 1) == 0) {
        return;
    }

    selection = -1;
    if (*(u32 *)(input + 0x1E0) & 1) {
        selection = 1;
    } else if (*(u32 *)(input + 0x1E4) & 1) {
        selection = 0;
    } else if (input[3]) {
        selection = *(s32 *)(state + 0x830) ^ 1;
    }

    message = -1;
    if (selection == 0) {
        message = 0x289E;
    } else if (selection == 1) {
        message = 0x28A3;
    }

    if (message >= 0) {
        s32 time;

        *(s32 *)(input + 0x18) = game_frame_count;
        time = game_frame_count;
        *(s32 *)(state + 0x830) = selection;
        *(s32 *)(state + 0x810) = time;
    }
}
