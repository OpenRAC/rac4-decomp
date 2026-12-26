#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void copy_aligned(s32, void *, s32);
extern s32 camera_volume_grid;

/* Copies a level data block, its stored size plus 0x4000 bytes, to the arena, records its
   address at `camera_volume_grid` and aligns the position to 64 bytes. */
void level_camera_volume_grid_load(s32 *source, s32 *arena_pos) {
    s32 size = *source + 0x4000;
    camera_volume_grid = *arena_pos;
    *arena_pos += size;
    copy_aligned(camera_volume_grid, source + 4, size);
    *arena_pos = (*arena_pos + 0x3F) & 0xFFFFFFC0;
}
