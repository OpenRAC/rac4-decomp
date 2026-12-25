#include "common.h"
#include "names/game.h"

extern void copy_aligned(s32, void *, s32);
extern s32 D_00222140;

/* Copies a level data block, its stored size plus 0x4000 bytes, to the arena, records its
   address at D_00222140 and aligns the position to 64 bytes. */
void func_L00_005D3B70(s32 *source, s32 *arena_pos) {
    s32 size = *source + 0x4000;
    D_00222140 = *arena_pos;
    *arena_pos += size;
    copy_aligned(D_00222140, source + 4, size);
    *arena_pos = (*arena_pos + 0x3F) & 0xFFFFFFC0;
}
