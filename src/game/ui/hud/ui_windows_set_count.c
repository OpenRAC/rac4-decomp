#include "common.h"
#include "names/game.h"

extern void ui_window_show(s32 player, s32 slot);
extern void ui_window_hide(s32 player, s32 slot);
/* Shows the first count of a player's two windows and hides the rest. */
void ui_windows_set_count(s32 player, s32 count)
{
    s32 i = 0;
    for (; i < count; i++)
        ui_window_show(player, i);
    for (; i < 2; i++)
        ui_window_hide(player, i);
}
