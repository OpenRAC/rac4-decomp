#include "common.h"
#include "names/game.h"

extern void moby_delete(s32);
extern void func_0046C7D0(void *, s32);
/* Releases each of the two active effects in the moby's private data (at 0xF0, 0x40 apart), then
   calls `moby_delete` on the moby, probably deleting it. */
void func_00415EC8(s32 *moby) {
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
            func_0046C7D0(moby, effect);
        }
        effect += 0x40;
        i -= 1;
        active += 0x40;
    } while (i >= 0);
    moby_delete(moby);
}
