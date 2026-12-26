#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Mission {
    u8 pad0[0xA];
    u8 count;
    u8 padB;
} Mission;

typedef struct Progress {
    Mission missions[64];
    u8 flags;
    u8 pad301[3];
} Progress;

extern Progress level_progress[];
extern s32 challenge_id_get(s32, s32);
extern u8 *challenge_def_get(s32);

// Adds up the counts of the missions the player has started in levels 1 to 15, skipping
// missions whose record has a non-zero word at +0x18 and the first nine missions of levels
// 1 and 0x15. The sum goes through a temporary; retail keeps the count as the first operand.
s32 mission_points_earned(void) {
    s32 lvl;
    s32 m;
    s32 total;

    total = 0;
    for (lvl = 1; lvl < 16; lvl++) {
        for (m = 0; m < 64; m++) {
            if ((level_progress[(lvl - 1) % 20].missions + m)->count - 1 < 0) {
                continue;
            }
            if (*(s32 *)(challenge_def_get(challenge_id_get(lvl, m)) + 0x18) != 0) {
                continue;
            }
            if ((lvl == 1 || lvl == 0x15) && m < 9) {
                continue;
            }
            {
                s32 t = (level_progress[(lvl - 1) % 20].missions + m)->count + total;
                total = t;
            }
        }
    }
    return total;
}
