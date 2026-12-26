#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_L00_005BCCA8(s32, void *, s32);
extern s32 level_asset_pointers[];

/* Copies a shared data block to the allocation position, then patches the listed pvars slots
   with addresses inside it. */
void pvar_shared_data_load(s32 *source, s32 block_table, s32 *arena_pos) {
    s32 size;
    s32 base;
    s32 count;
    s32 i;
    size = *source++;
    base = *arena_pos;
    count = *source;
    source += 3;
    *arena_pos = (base + size + 0x3F) & 0xFFFFFFC0;
    if (size != 0) {
        func_L00_005BCCA8(base, source, size);
    }
    source = (s32 *)((u8 *)source + size);
    if (count > 0) {
        i = count;
        do {
            s32 v = source[0];
            s32 off = v >> 16;
            s32 a = *(s32 *)((v & 0xFFFF) * 8 + block_table);
            i--;
            if (a >= level_asset_pointers[8]) {
                *(s32 *)(a + off) = base + source[1];
            }
            source += 2;
        } while (i != 0);
    }
}
