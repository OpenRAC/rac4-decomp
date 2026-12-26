#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 target_claims_short[];

/* Clear every word equal to arg0 in the 0x20-entry table `target_claims_short`, entries 16 bytes apart. */
void target_claims_release(s32 arg0) {
    s32 i = 0x1F;
    u8 *base = target_claims_short;
    s32 *p = (s32 *)(base + 4);
    do {
        if (*p == arg0) {
            *p = 0;
        }
        i--;
        p += 4;
    } while (i >= 0);
}
