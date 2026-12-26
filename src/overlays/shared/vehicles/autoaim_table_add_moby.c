/* cflags: -O1 -G8 -fschedule-insns -fschedule-insns2 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 is_multiplayer;
extern u8 *moby_pool_end;
extern u32 autoaim_table_l00[];

/* Store the object in a specified slot or look backwards for a free or matching slot. */
void autoaim_table_add_moby(u8 *object, s32 slot)
{
    u32 value = (u32)object;
    s32 i;
    u32 *p, *current;
    s32 aboveLimit;

    if (is_multiplayer != 1) return;
    aboveLimit = 1;
    if (value <= (u32)moby_pool_end) aboveLimit = 0;
    if (aboveLimit && slot == -1) return;

    if (slot == -1) {
        i = 255;
        p = autoaim_table_l00 + i;
        current = p;
        /* Check the index before reading each slot, including the first one. */
        goto check;
        for (;;) {
            p = (u32 *)((u32)current - sizeof(*current));
            --i;
            current = p;
check:
            if (i < 0) return;
            if (!*current || *current == value) {
                *p = value;
                return;
            }
        }
    }
    autoaim_table_l00[slot] = value;
}
