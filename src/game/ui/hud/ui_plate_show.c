#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_full_screen_plates_short[];
extern u8 ui_player_plates_short[];

/* Mark the +0x24 byte of one 0x30-byte entry: the `ui_full_screen_plates_short` table when mode is
   4, otherwise the mode-strided (0x200) `ui_player_plates_short` table. */
void ui_plate_show(s32 mode, s32 index)
{
    u8 *target;

    if (mode == 4) {
        target = ui_full_screen_plates_short + index * 0x30;
    } else {
        s32 row = index * 0x30;
        u8 *base = ui_player_plates_short + (mode << 9);
        target = base + row;
    }
    target[0x24] = 1;
}
