#include "common.h"
#include "names/game.h"

extern int gui_context_current(void);
extern char *local_hero_get(int);
extern s32 weapon_get_level(void *, s32);
/* Choose the resource identifier from the current slot mode. */
int item_select_get_level_icon(void)
{
    int r = 0x75A9;
    int s = weapon_get_level(*(void **)(local_hero_get(gui_context_current()) + 0x26E4), 1);
    switch (s) {
    case 0:
        break;
    case 1:
        r = 0x75AA;
        break;
    case 2:
        r = 0x75AB;
        break;
    case 3:
        r = 0x75AD;
        break;
    }
    return r;
}
