/* cflags: -ffast-math */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern u8 *hero_pointers_short[];

/* Raises each hero's noted health to the current one and returns 1 once a hero has less than was noted; 0 in the
   first second. */
s32 no_damage_objective_is_failed(u8 *obj)
{
    u8 *data = *(u8 **)(obj + 0xAC);
    f32 *slot;
    u8 **entry;
    s32 i;
    u8 *p;
    if (game_frame_count < 60)
        return 0;
    slot = (f32 *)(data + 0x6C);
    entry = hero_pointers_short;
    p = *entry;
    i = 0;
    do {
        entry++;
        if (p) {
            f32 *bound = (f32 *)(p + 0x2E20);
            *slot = *slot < *bound ? *bound : *slot;
            if (*bound < *slot)
                return 1;
        }
        i++;
        slot++;
        p = *entry;
    } while (i < 10);
    return 0;
}
