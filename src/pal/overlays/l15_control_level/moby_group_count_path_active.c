#include "common.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

extern s32 moby_path_mover_is_at_end(u8 *);
extern s32 moby_array;
extern s32 moby_group_max;
extern s16 *moby_group_lists[];

/* Count list entries whose byte 0x20 is not 7, walking the halfword chain at table[state+0x274]. */
s32 moby_group_count_path_active(u8 *obj) {
    u8 *state;
    s16 *cursor;
    s32 count;
    s32 index;
    u32 entry;

    state = *(u8 **)(obj + 0xAC);
    cursor = moby_group_lists[*(s32 *)(state + 0x274)];
    count = 0;
    for (;;) {
        index = *(s32 *)(state + 0x274);
        if ((index & 0xFF) == 0xFF)
            break;
        if (moby_group_max < index)
            break;
        if (cursor == 0)
            break;
        if (cursor[-1] < 0 && cursor != moby_group_lists[index])
            break;
        entry = ((u32)moby_array) + ((((u32)(*(u16 *)cursor)) & 0x7FFF) << 8);
        if (entry == 0)
            break;
        cursor += 1;
        if (moby_path_mover_is_at_end((u8 *)entry) == 0)
            count += 1;
    }
    return count;
}
