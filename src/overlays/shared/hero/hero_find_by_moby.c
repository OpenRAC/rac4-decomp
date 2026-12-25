/* cflags: -O2 -G0 -Wuninitialized */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/hero/hero_find_by_moby.c, with the US names. */
#include "common.h"

#include "pal/l05_00363038.h"
#include "names/level_05.h"
#include "names/levels.h"

/* Returns the hero whose moby (the word at +0x2EF0) is the given one, or null. */
void *hero_find_by_moby(s32 moby) {
    s32 i;
    u8 **slot;
    u8 *hero;

    i = 0;
    hero = hero_list[0];
    slot = hero_list;
loop_1:
    slot = (u8 **)((unsigned char *)(slot) + (4));
    if (hero != NULL) {
        i = i + 1;
        if ((*(s32 *)((u8 *)(hero) + (0x2EF0))) == moby) {
            return hero;
        }
        goto block_5;
    }
    i = i + 1;
block_5:
    hero = *slot;
    if (i >= 0xA) {
        return NULL;
    }
    goto loop_1;
}
