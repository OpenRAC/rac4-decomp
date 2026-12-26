#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_full_screen_windows_short[];
extern u8 ui_player_windows_short[];

// Clears byte 0x34 of one 0x3C-byte entry: player 4 indexes `ui_full_screen_windows_short`, others index `ui_player_windows_short` by 512-byte blocks.
void ui_window_hide(s32 player, s32 index)
{
    u8 *target;

    if (player == 4) {
        target = ui_full_screen_windows_short + index * 0x3C;
    } else {
        s32 row = index * 0x3C;
        u8 *base = ui_player_windows_short + (player << 9);
        target = base + row;
    }
    target[0x34] = 0;
}
