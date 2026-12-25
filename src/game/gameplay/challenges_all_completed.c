#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern int level_challenge_flags[];
/* Returns 1 when all 15 challenge bits are set on every level from 1 to 15, skipping levels 3,
   9, 12 and 15. */
int challenges_all_completed(void)
{
    int i;
    for (i = 1; i < 16; i++) {
        if (i == 3 || i == 9 || i == 12 || i == 15)
            continue;
        if ((level_challenge_flags[(i - 1) % 20] & 0x7FFF) != 0x7FFF)
            return 0;
    }
    return 1;
}
