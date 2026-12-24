#include "common.h"

extern s32 func_0054AA58(s32 arg0);
extern s32 func_0054AAD8(s32 arg0);
extern u8 D_001F87F0[];

/* Whether the player of this slot (counted from 1) is flagged. */
static __inline__ s32 flagged(s32 player) {
    s32 flags = D_001F87F0[((player - 1) % 20) * 0x304 + 0x300];

    flags >>= 1;
    return flags & 1;
}

static __inline__ s32 owned(s32 player, s32 item) {
    return D_001F87F0[((player - 1) % 20) * 0x304 + item * 12 + 9];
}

/* Counts the owned items of every player whose second flag bit is set. */
s32 func_004D8260(void) {
    s32 count = 0;
    s32 i;
    s32 j;
    s32 player;

    for (i = 0; i < 15; i++) {
        player = i + 1;
        if (flagged(player)) {
            for (j = 0; j < func_0054AA58(func_0054AAD8(player)); j++) {
                if (owned(player, j)) {
                    count++;
                }
            }
        }
    }
    return count;
}
