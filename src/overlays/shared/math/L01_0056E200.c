/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"

extern s32 func_L00_005E60D0(s32, s32);
extern void func_L01_0056E4B0(void *, void *, void *);
extern u8 *level_cuboids[];

/* Picks a random cuboid of the group and picks a random point on it. */
void func_L01_0056E200(void *group, void *out, void *keep_height) {
    s32 count = *(s16 *)((u8 *)group + 0x12);
    if (count > 0) {
        s32 index = func_L00_005E60D0(0, count - 1);
        s32 *entries = *(s32 **)((u8 *)group + 0x20);
        s32 value = entries[index];
        func_L01_0056E4B0(level_cuboids[0] + (value << 7), out, keep_height);
    }
}
