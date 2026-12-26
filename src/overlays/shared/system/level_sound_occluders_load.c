/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void fill_words(s32, s32, s32);
extern void copy_aligned(s32, void *, s32);
extern s32 sound_occluder_shapes;
extern s32 sound_occluder_count;

/* Reserves room for a table of 0x80-byte records from level data, stores its address at
   `sound_occluder_shapes` and count at `sound_occluder_count`, clears it and copies the records. */
void level_sound_occluders_load(u8 *source, s32 *arena_pos) {
    s32 i;
    s32 count;

    count = *(s32 *)source;
    sound_occluder_count = count;
    sound_occluder_shapes = *arena_pos;
    *arena_pos = (*arena_pos + (count << 7) + 0x3F) & 0xFFFFFFC0;
    source += 0x10;
    if (sound_occluder_count != 0) {
        fill_words(sound_occluder_shapes, 0, sound_occluder_count << 7);
    }
    for (i = 0; i < sound_occluder_count; i++) {
        copy_aligned(sound_occluder_shapes + (i << 7), source, 0x80);
        source += 0x80;
    }
}
