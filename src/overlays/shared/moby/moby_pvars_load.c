#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { u8 pad0[0xAC]; s32 pvars; u8 padB0[0xBC-0xB0]; s16 class_id; } Type1;
extern Type1 *moby_array;
extern Type1 *moby_pool_end;
void func_L00_005BCCA8(s32, s32, s32);
/* Copies each moby's pvars block to the allocation position and replaces the block index in the
   moby with its address; mobys without a class id get zero. */
void moby_pvars_load(s32 *block_table, s32 block_data, s32 *arena_pos, Type1 *start, Type1 *end) {
    Type1 *moby = start != 0 ? start : moby_array;
    Type1 *moby_end = end != 0 ? end : moby_pool_end;
    if (moby != moby_end) {
        do {
            if (moby->class_id == 0) moby->pvars = 0;
            else if (moby->pvars < 0) moby->pvars = 0;
            else {
                s32 *entry = (s32 *)(moby->pvars * 8 + (u32)block_table);
                s32 size = entry[1];
                s32 offset = entry[0];
                moby->pvars = *arena_pos;
                func_L00_005BCCA8(*arena_pos, block_data + offset, size);
                entry[0] = *arena_pos;
                *arena_pos += size;
            }
            moby = (Type1 *)((u8 *)moby + 0x100);
        } while (moby != moby_end);
    }
    *arena_pos = (*arena_pos + 0x3F) & 0xFFFFFFC0;
}
