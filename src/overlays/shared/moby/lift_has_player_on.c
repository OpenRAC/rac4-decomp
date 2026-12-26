/* cflags: -O2 -G0 -Wuninitialized */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/moby/lift_has_player_on.c, with the US names. */
#include "common.h"

#include "pal/l05_00363038.h"
#include "names/level_05.h"
#include "names/levels.h"

/* Returns 1 when any of the ten players has the given moby in its +0x2EC word, else 0. */
s32 lift_has_player_on(s32 moby) {
    s32 i;
    u8 **slot;
    u8 *player;

    i = 0;
    player = hero_list[0];
    slot = hero_list;
loop_1:
    slot = (u8 **)((unsigned char *)(slot) + (4));
    if (player != NULL) {
        i = i + 1;
        if ((*(s32 *)((u8 *)(player) + (0x2EC))) == moby) {
            return 1;
        }
        goto block_5;
    }
    i = i + 1;
block_5:
    player = *slot;
    if (i >= 0xA) {
        return 0;
    }
    goto loop_1;
}
