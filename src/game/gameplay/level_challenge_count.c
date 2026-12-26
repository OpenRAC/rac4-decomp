#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 level_challenge_flags_view[];

/* Returns how many of the 15 challenge bits of level are set. */
s32 level_challenge_count(s32 level) {
    s32 i;
    s32 count;

    count = 0;
    i = 0;
    do {
        count += (level_challenge_flags_view[(level - 1) % 20] >> i) & 1;
        i += 1;
    } while (i < 0xF);
    return count;
}
