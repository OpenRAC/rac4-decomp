#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void mem_copy_quadword_pairs(s32, s32, s32);
extern u8 *gameplay_camera_table;
extern s32 level_camera_count;

/* Copies the data block of each record in the table at `gameplay_camera_table` to the allocation position and
   replaces the record's index with the block's address, or zero for a negative index. */
void level_camera_vars_load(s32 block_table, s32 block_data, s32 *arena_pos) {
    s32 i = 0;

    for (; i < level_camera_count; i++) {
        u8 *p = (u8 *)((i << 5) + (u32)gameplay_camera_table);
        s32 idx = *(s32 *)(p + 0x1C);
        if (idx < 0) {
            *(s32 *)(p + 0x1C) = 0;
        } else {
            s32 *e = (s32 *)((idx << 3) + block_table);
            s32 size = e[1];
            s32 off = e[0];
            *(s32 *)(p + 0x1C) = *arena_pos;
            mem_copy_quadword_pairs(*arena_pos, block_data + off, size);
            e[0] = *arena_pos;
            *arena_pos += size;
        }
    }
}
