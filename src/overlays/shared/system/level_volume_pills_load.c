/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void fill_words(s32, s32, s32);
extern void copy_aligned(s32, void *, s32);
extern s32 volume_pills;
extern s32 volume_pill_count;

/* Reserves room for a table of 0x90-byte records from level data, stores its address at
   `volume_pills` and count at `volume_pill_count`, clears it and copies the records. */
void level_volume_pills_load(u8 *source, s32 *arena_pos) {
    s32 i;
    s32 count;

    count = *(s32 *)source;
    volume_pill_count = count;
    volume_pills = *arena_pos;
    *arena_pos = (*arena_pos + count * 0x90 + 0x3F) & 0xFFFFFFC0;
    source += 0x10;
    if (volume_pill_count != 0) {
        fill_words(volume_pills, 0, volume_pill_count * 0x90);
    }
    for (i = 0; i < volume_pill_count; i++) {
        copy_aligned(volume_pills + i * 0x90, source, 0x90);
        source += 0x80;
    }
}
