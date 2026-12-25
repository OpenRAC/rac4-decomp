/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void fill_words(s32, s32, s32);
extern void copy_aligned(s32, void *, s32);
extern s32 D_002224FC;
extern s32 D_00222500;

/* Reserves room for a table of 0x90-byte records from level data, stores its address at
   D_002224FC and count at D_00222500, clears it and copies the records. */
void func_L00_005D3830(u8 *source, s32 *arena_pos) {
    s32 i;
    s32 count;

    count = *(s32 *)source;
    D_00222500 = count;
    D_002224FC = *arena_pos;
    *arena_pos = (*arena_pos + count * 0x90 + 0x3F) & 0xFFFFFFC0;
    source += 0x10;
    if (D_00222500 != 0) {
        fill_words(D_002224FC, 0, D_00222500 * 0x90);
    }
    for (i = 0; i < D_00222500; i++) {
        copy_aligned(D_002224FC + i * 0x90, source, 0x90);
        source += 0x80;
    }
}
