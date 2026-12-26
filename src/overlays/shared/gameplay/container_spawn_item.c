/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* C adapted from OpenRAC/rac3-decomp func_L03_0034BAF0,
 * src/levels/shared/L03_0034B440.c at cd0e7c20fd8a93116566ba2e024fa2f3536bd30c.
 * See THIRD_PARTY_NOTICES.md for the source's separate legal scope and credits. */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 moby_class_slot_table[];
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);

/* Spawns a moby of the class at the parent's position, rotation and light values, with the
   parent as owner. Returns it, or 0 when the class is 0 or not loaded. */
u8 *container_spawn_item(u8 *parent, s32 class_id) {
    u8 *moby;

    if (moby_class_slot_table[class_id] == 255) {
        return NULL;
    }
    if (class_id == 0) {
        return NULL;
    }
    moby = moby_spawn(class_id, 128);
    if (moby != NULL) {
        *(u128 *)(moby + 16) = *(u128 *)(parent + 16);
        *(u128 *)(moby + 240) = *(u128 *)(parent + 240);
        *(s64 *)(moby + 56) = *(s64 *)(parent + 56);
        *(u8 *)(moby + 48) = *(u8 *)(parent + 48);
        *(s16 *)(moby + 50) = *(u8 *)(parent + 48);
        *(u8 **)(moby + 184) = parent;
        *(u8 *)(moby + 49) = 1;
        if (*(s32 *)(moby + 36) != 0) {
            moby_update_bounds(moby);
        }
        return moby;
    }
    return NULL;
}
