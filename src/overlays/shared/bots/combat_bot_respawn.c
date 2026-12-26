#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern void func_L01_00495838();
extern void func_L01_00494FE0(void *);
extern void moby_unit_enable(void *);
extern void moby_set_state(void *, s32, s32);
/* Puts the bot back in play: resets its targeting and path fields, restores it and enters state
   2. */
void combat_bot_respawn(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    *(s16 *)(pvars + 0x4D6) = -1;
    pvars[0x4D8] = 0;
    pvars[0x4D9] = 0;
    pvars[0x485] = 0;
    func_L01_00495838();
    func_L01_00494FE0(moby);
    moby_unit_enable(moby);
    moby_set_state(moby, 2, 2);
}
