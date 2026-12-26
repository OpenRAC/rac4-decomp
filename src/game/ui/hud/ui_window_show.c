#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_full_screen_windows[];
extern u8 ui_player_windows[];

/* Mark the +0x34 byte of one 0x3C-byte entry: the `ui_full_screen_windows` table when mode is
   4, otherwise the mode-strided (0x200) `ui_player_windows` table. */
void ui_window_show(s32 mode, s32 index)
{
    u8 *target;

    if (mode == 4) {
        target = ui_full_screen_windows + index * 0x3C;
    } else {
        s32 row = index * 0x3C;
        u8 *base = ui_player_windows + (mode << 9);
        target = base + row;
    }
    target[0x34] = 1;
}
