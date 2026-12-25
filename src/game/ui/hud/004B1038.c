#include "common.h"

/* Clears bit arg0 in D_309650; if no bits remain, sets its third word to 2, otherwise calls func_0049A6B0(arg0, 0x200). */
extern void func_0049A6B0(s32 arg0, s32 arg1);
extern s32 D_309650[];

/* Removes a player from the ranked scoreboard's viewer mask; when none remain it sets state 2,
   otherwise it clears that player's overlay bit 0x200. */
void func_004B1038(s32 player) {
    s32 viewers;

    viewers = D_309650[0] & ~(1 << player);
    D_309650[0] = viewers;
    if (viewers == 0) {
        D_309650[2] = 2;
        return;
    }
    func_0049A6B0(player, 0x200);
}
