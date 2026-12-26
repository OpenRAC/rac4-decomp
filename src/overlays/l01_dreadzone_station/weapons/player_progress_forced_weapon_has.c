#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 player_progress[];

/* Returns 1 if arg matches any nonzero byte among four at +0x29 of a global table. */
s32 player_progress_forced_weapon_has(s32 arg) {
    s32 i = 0;
    u8 *base = player_progress;
    u8 *p = base + 0x29;
    do {
        u8 v = *p;
        i++;
        if (v != 0) {
            if (v == arg) {
                return 1;
            }
        }
        p++;
    } while (i < 4);
    return 0;
}
