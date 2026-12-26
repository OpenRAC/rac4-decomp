#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 challenge_set_count(s32 arg0);
extern s32 level_get_challenge_set(s32 arg0);
extern u8 level_progress[];

/* Whether the player of this slot (counted from 1) is flagged. */
static __inline__ s32 flagged(s32 player) {
    s32 flags = level_progress[((player - 1) % 20) * 0x304 + 0x300];

    flags >>= 1;
    return flags & 1;
}

static __inline__ s32 owned(s32 player, s32 item) {
    return level_progress[((player - 1) % 20) * 0x304 + item * 12 + 9];
}

/* Counts the completed challenges of every level of 1 to 15 whose progress flag bit 1 is set. */
s32 challenges_count_completed(void) {
    s32 count = 0;
    s32 i;
    s32 j;
    s32 player;

    for (i = 0; i < 15; i++) {
        player = i + 1;
        if (flagged(player)) {
            for (j = 0; j < challenge_set_count(level_get_challenge_set(player)); j++) {
                if (owned(player, j)) {
                    count++;
                }
            }
        }
    }
    return count;
}
