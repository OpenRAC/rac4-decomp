/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/frontbin/3B0048.c func_003B0470.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 prefix[0x48];
    s32 base;
    s32 size;
    u8 gap[8];
    s32 cursor;
} Ring;
/* Returns up to two spans of the ring that are free to fill, in multiples of 1024 bytes and
   stopping 1024 bytes short of the read position. */
void audio_decoder_free_spans(s32 *first, s32 *first_size, s32 *second, s32 *second_size, const Ring *ring, s32 position)
{
    s32 size = ring->size;
    s32 cursor = ring->cursor;
    s32 free_bytes = (((position + size) - cursor) - 0x400) % size;
    if ((u32)(position - cursor) < 0x400U) {
        *first = ring->base;
        *first_size = 0;
        *second = ring->base;
        *second_size = 0;
        return;
    }
    free_bytes = (free_bytes / 1024) * 1024;
    if (size - cursor >= free_bytes) {
        *first = ring->base + cursor;
        *first_size = free_bytes;
        *second = 0;
        *second_size = 0;
        return;
    }
    *first = ring->base + cursor;
    *first_size = ring->size - ring->cursor;
    *second = ring->base;
    *second_size = free_bytes - (ring->size - ring->cursor);
}
