/* cflags: -G16 */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
typedef struct { u8 pad[0x14]; u8 flag; u8 rest[3]; } Slot;
extern Slot command_menu_entries_l41[][4];
f32 command_menu_press_amounts_l41[4] = {0};

/* Returns 1 when none of the player's four command menu slots is flagged as pressed and the menu
   timer has run out. */
s32 command_menu_is_idle(s32 player)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (command_menu_entries_l41[player][i].flag)
            return 0;
    }
    if (command_menu_press_amounts_l41[player] > 0.0f)
        return 0;
    return 1;
}
