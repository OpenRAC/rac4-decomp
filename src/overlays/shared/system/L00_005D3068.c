#include "common.h"

extern void func_004537D0(s32, s32, s32);
extern u8 *D_002220D0;
extern s32 D_002220D4;

/* Copies the data block of each record in the table at D_002220D0 to the allocation position and
   replaces the record's index with the block's address, or zero for a negative index. */
void func_L00_005D3068(s32 block_table, s32 block_data, s32 *arena_pos) {
    s32 i = 0;

    for (; i < D_002220D4; i++) {
        u8 *p = (u8 *)((i << 5) + (u32)D_002220D0);
        s32 idx = *(s32 *)(p + 0x1C);
        if (idx < 0) {
            *(s32 *)(p + 0x1C) = 0;
        } else {
            s32 *e = (s32 *)((idx << 3) + block_table);
            s32 size = e[1];
            s32 off = e[0];
            *(s32 *)(p + 0x1C) = *arena_pos;
            func_004537D0(*arena_pos, block_data + off, size);
            e[0] = *arena_pos;
            *arena_pos += size;
        }
    }
}
