#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

/* Builds a 256-entry palette with a bit-swapped index from a byte table, then calls the uploader. */
extern void flush_cache(s32);
extern s32 screen_region_clut_buffers[];

s32 inverse_alpha_palette_index = 0;

/* Turns 256 byte values into a palette of inverted, halved alpha in the hardware's swizzled
   entry order, alternating between two buffers. */
void palette_build_inverse_alpha(u8 *values) {
    s32 i;
    s32 entry_index;
    s32 *entry;
    s32 palette;
    s32 buffer_index;

    buffer_index = inverse_alpha_palette_index ^ 1;
    inverse_alpha_palette_index = buffer_index;
    palette = (s32)((u8 *)screen_region_clut_buffers + (buffer_index << 10));
    for (i = 0; i < 0x100; i++) {
        entry_index = (i & 0xE7) | ((i & 8) << 1) | ((i & 0x10) >> 1);
        entry = (s32 *)((entry_index << 2) + palette);
        *entry = ((0xFF - values[i]) >> 1) << 24;
    }
    flush_cache(0);
}
