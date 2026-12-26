#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_full_screen_plates_short[];
extern u8 ui_player_plates_short[];

// Clears byte 0x24 of one 0x30-byte entry: player 4 indexes `ui_full_screen_plates_short`, others index `ui_player_plates_short` by 512-byte blocks.
void ui_plate_hide(s32 player, s32 index)
{
    u8 *target;

    if (player == 4) {
        target = ui_full_screen_plates_short + index * 0x30;
    } else {
        s32 row = index * 0x30;
        u8 *base = ui_player_plates_short + (player << 9);
        target = base + row;
    }
    target[0x24] = 0;
}
