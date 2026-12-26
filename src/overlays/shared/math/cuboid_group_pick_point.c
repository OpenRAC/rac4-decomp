/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_L00_005E60D0(s32, s32);
extern void box_pick_ground_point(void *, void *, void *);
extern u8 *level_cuboids[];

/* Picks a random cuboid of the group and picks a random point on it. */
void cuboid_group_pick_point(void *group, void *out, void *keep_height) {
    s32 count = *(s16 *)((u8 *)group + 0x12);
    if (count > 0) {
        s32 index = func_L00_005E60D0(0, count - 1);
        s32 *entries = *(s32 **)((u8 *)group + 0x20);
        s32 value = entries[index];
        box_pick_ground_point(level_cuboids[0] + (value << 7), out, keep_height);
    }
}
