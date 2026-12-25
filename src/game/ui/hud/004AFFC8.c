#include "common.h"

/* Clears bit arg0 in D_3095B0; if no bits remain, sets its second word to 2, otherwise calls func_0049A6B0(arg0, 0x40). */
extern void func_0049A6B0(s32 arg0, s32 arg1);
extern s32 D_3095B0[];

/* Removes a player from the team scoreboard's viewer mask; when none remain it sets state 2,
   otherwise it clears that player's overlay bit 0x40. */
void func_004AFFC8(s32 player) {
    s32 viewers;

    viewers = D_3095B0[0] & ~(1 << player);
    D_3095B0[0] = viewers;
    if (viewers == 0) {
        D_3095B0[1] = 2;
        return;
    }
    func_0049A6B0(player, 0x40);
}
