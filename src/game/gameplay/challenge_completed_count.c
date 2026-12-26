#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 level_challenge_flags_view[];

static inline s32 bitCount(s32 i) {
    s32 n = 0;
    if (i != 0xF) {
        if (i != 0x23) {
            n = 0xF;
        }
    }
    return n;
}

static inline s32 bitTest(s32 i, s32 j) {
    s32 k = i % 20;
    return (level_challenge_flags_view[k] >> j) & 1;
}

/* Returns the number of completed challenges over levels 1 to 14, 15 per level. */
s32 challenge_completed_count(void) {
    s32 total = 0;
    s32 i;
    s32 j;

    for (i = 1; i < 0x10; i++) {
        s32 n = bitCount(i);
        for (j = 0; j < n; j++) {
            total += bitTest(i - 1, j);
        }
    }
    return total;
}
