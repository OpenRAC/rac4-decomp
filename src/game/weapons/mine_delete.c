#include "common.h"
#include "names/game.h"

extern void moby_delete(s32);
extern void moby_remove_joint_modifier(void *, s32);
/* Releases each of the two active effects in the moby's private data (at 0xF0, 0x40 apart), then
   calls `moby_delete` on the moby, probably deleting it. */
void mine_delete(s32 *moby) {
    s32 i;
    s32 temp_v0;
    s32 effect;
    u8 *active;

    i = 1;
    temp_v0 = moby[0x2B];
    effect = temp_v0 + 0xF0;
    active = (u8 *) temp_v0 + 0xF1;
    do {
        if (*active != 0) {
            moby_remove_joint_modifier(moby, effect);
        }
        effect += 0x40;
        i -= 1;
        active += 0x40;
    } while (i >= 0);
    moby_delete(moby);
}
