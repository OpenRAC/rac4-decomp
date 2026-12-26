#include "common.h"

#include "pal/player_slots.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
extern void func_00474368(void *, s32, s32);

/* Find a linked player state that requires changing the object's state to five. */
s32 platform_check_hero_standing(u8 *object) {
    u8 *player;
    s32 i;

    if (object[0x20] != 1) {
        return 1;
    }
    /* The loop's last read-ahead stays in the overlay's mapped table storage. */
    for (i = 0, player = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_pointers[++i]) {
        if (player != 0 && *(u8 **)(player + 0x2EC) == object &&
            *(s32 *)(player + 0x2F0) >= 3) {
            func_00474368(object, 5, -1);
            return 1;
        }
    }
    return 0;
}
