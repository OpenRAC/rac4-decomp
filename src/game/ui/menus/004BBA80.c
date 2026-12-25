#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Sets the transition flags and schedules mode 21 for the current slot. */
extern u8 D_0021F939, D_0021F938, D_0021F93A;
u8 D_0021F8E8 = 0;
extern s32 current_level;
extern s32 gui_context_current(void);
extern void func_0049B1A0(s32, s32);
/* Unless the level rules forbid it, sets the pending flags and pushes menu screen 21 for the
   current player. */
void func_004BBA80(void)
{
    if ((D_0021F939 || current_level != 15) && current_level != 35) {
        s32 player = gui_context_current();
        D_0021F938 = 1;
        D_0021F93A = 1;
        D_0021F8E8 = 1;
        func_0049B1A0(player, 21);
    }
}
