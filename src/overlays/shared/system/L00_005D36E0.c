#include "common.h"

extern s32 D_00222334;
extern s32 D_00222338;

typedef int u128 __attribute__((mode(TI)));

/* Loads a table of 0x20-byte records and their shared data block into the arena, then points
   each record at its part of the block. */
void func_L00_005D36E0(s32 *source, s32 *arena_pos) {
    s32 count;
    s32 size;
    s32 src_off;
    s32 base;
    u8 *src;
    s32 i;
    count = source[0];
    D_00222338 = count;
    src_off = source[1];
    size = source[2];
    src = (u8 *)source + src_off;
    D_00222334 = *arena_pos;
    *arena_pos = (*arena_pos + (count << 5) + 0x3F) & 0xFFFFFFC0;
    source += 4;
    for (i = 0; i < D_00222338; i++) {
        *(u128 *)((i << 5) + D_00222334) = *(u128 *)source;
        source += 4;
        *(s32 *)((i << 5) + D_00222334 + 0x14) = *source;
        *(s32 *)((i << 5) + D_00222334 + 0x18) = 0;
        source += 4;
    }
    base = *arena_pos;
    *arena_pos = (base + size + 0x3F) & 0xFFFFFFC0;
    if (size != 0) {
        func_L00_005BCCA8(base, src, size);
    }
    for (i = 0; i < D_00222338; i++) {
        *(s32 *)((i << 5) + D_00222334 + 0x10) = base + *source;
        source++;
    }
}
