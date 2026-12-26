/* cflags: */
/* C from the PAL source src/pal/game/render/viewport_layout_for_view.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 split_screen_mode;
/* Returns the viewport layout number for a view: it depends on the split mode (1 to 3) and on
   which view is asked for; index 4 and unknown modes give 0. */
s32 viewport_layout_for_view(s32 index)
{
    s32 split_mode = split_screen_mode;
    if (index == 4)
        return 0;
    if (split_mode == 1)
        goto single;
    if (split_mode < 2)
        goto zero;
    if (split_mode != 2) {
        if (split_mode != 3)
            goto zero;
        switch (index) {
        case 3: return 9;
        case 2: return 8;
        case 1: return 7;
        case 0: return 6;
        default: break;
        }
    }
    if (index == 1)
        goto fourth;
    if (index < 2)
        goto third;
    if (index != 2)
        goto third;
    return 5;
fourth:
    return 4;
third:
    return 3;
single:
    if (index == 0)
        goto first;
    if (index == split_mode)
        return 2;
first:
    return 1;
zero:
    return 0;
}
