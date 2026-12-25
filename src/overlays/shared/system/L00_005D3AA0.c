/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void fill_words(s32, s32, s32);
extern void copy_aligned(s32, void *, s32);
extern s32 D_0022250C;
extern s32 D_00222510;

/* Reserves room for a table of 0x80-byte records from level data, stores its address at
   D_0022250C and count at D_00222510, clears it and copies the records. */
void func_L00_005D3AA0(u8 *source, s32 *arena_pos) {
    s32 i;
    s32 count;

    count = *(s32 *)source;
    D_00222510 = count;
    D_0022250C = *arena_pos;
    *arena_pos = (*arena_pos + (count << 7) + 0x3F) & 0xFFFFFFC0;
    source += 0x10;
    if (D_00222510 != 0) {
        fill_words(D_0022250C, 0, D_00222510 << 7);
    }
    for (i = 0; i < D_00222510; i++) {
        copy_aligned(D_0022250C + (i << 7), source, 0x80);
        source += 0x80;
    }
}
