#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 player_progress[];

/* Clear matching bytes in a four-entry slice of `player_progress`. */
void player_progress_forced_weapon_remove(s32 arg0) {
    s32 i = 3;
    u8 *base = player_progress;
    u8 *p = base + 0x29;
    do {
        if (*p == arg0) {
            *p = 0;
        }
        i--;
        p++;
    } while (i >= 0);
}
