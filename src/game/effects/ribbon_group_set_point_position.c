#include "common.h"
#include "names/game.h"

/* Stores the 16-byte value at position into the entry of each slot in arg1's table, offset by point_index << 6. */
typedef int u128 __attribute__((mode(TI)));

/* Copies a 16-byte position into point point_index of every ribbon of a group. */
void ribbon_group_set_point_position(s32 arg0, u8 *group, s32 point_index, u128 *position) {
    s32 i;
    s32 *p;

    i = 0;
    if (*(s32 *)(group + 0xA4) > 0) {
        point_index = point_index << 6;
        p = (s32 *)(group + 0x10);
        do {
            i++;
            *(u128 *)(point_index + *p + 0x10) = *position;
            p++;
        } while (i < *(s32 *)(group + 0xA4));
    }
}
