/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void fill_words(s32, s32, s32);
extern void copy_aligned(s32, void *, s32);
extern s32 volume_spheres;
extern s32 volume_sphere_count;

/* Reserves room for a table of 0x80-byte records from level data, stores its address at
   `volume_spheres` and count at `volume_sphere_count`, clears it and copies the records. */
void level_volume_spheres_load(u8 *source, s32 *arena_pos) {
    s32 i;
    s32 count;

    count = *(s32 *)source;
    volume_sphere_count = count;
    volume_spheres = *arena_pos;
    *arena_pos = (*arena_pos + (count << 7) + 0x3F) & 0xFFFFFFC0;
    source += 0x10;
    if (volume_sphere_count != 0) {
        fill_words(volume_spheres, 0, volume_sphere_count << 7);
    }
    for (i = 0; i < volume_sphere_count; i++) {
        copy_aligned(volume_spheres + (i << 7), source, 0x80);
        source += 0x80;
    }
}
