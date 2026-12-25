/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"

extern void fill_words(s32, s32, s32);
extern void copy_aligned(s32, void *, s32);
extern s32 sound_occluder_shapes;
extern s32 D_002224E4;

/* Reserves room for a table of 0x80-byte records from level data, stores its address at
   `sound_occluder_shapes` and count at D_002224E4, clears it and copies the records. */
void func_L00_005D3910(u8 *source, s32 *arena_pos) {
    s32 i;
    s32 count;

    count = *(s32 *)source;
    D_002224E4 = count;
    sound_occluder_shapes = *arena_pos;
    *arena_pos = (*arena_pos + (count << 7) + 0x3F) & 0xFFFFFFC0;
    source += 0x10;
    if (D_002224E4 != 0) {
        fill_words(sound_occluder_shapes, 0, D_002224E4 << 7);
    }
    for (i = 0; i < D_002224E4; i++) {
        copy_aligned(sound_occluder_shapes + (i << 7), source, 0x80);
        source += 0x80;
    }
}
