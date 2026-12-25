/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void fill_words(s32, s32, s32);
extern s32 D_002220D0;
extern s32 D_002220D4;

/* Reserves and fills the table of 0x20-byte records from level data, two vectors and two words
   each, and aligns the allocation position to 64 bytes. */
void func_L00_005D28F8(s32 *source, s32 *arena_pos) {
    s32 i;
    f32 *dst;
    s32 count;

    count = source[0];
    D_002220D4 = count;
    D_002220D0 = *arena_pos;
    *arena_pos += count << 5;
    source += 4;
    if (D_002220D4 != 0) {
        fill_words(D_002220D0, 0, D_002220D4 << 5);
    }
    *arena_pos = (*arena_pos + 0x3F) & 0xFFFFFFC0;
    i = 0;
    if (D_002220D4 > 0) {
        do {
            dst = (f32 *)(D_002220D0 + (i << 5));
            i++;
            *(s32 *)(dst + 3) = *source++;
            dst[0] = ((f32 *)source)[0];
            dst[1] = ((f32 *)source)[1];
            dst[2] = ((f32 *)source)[2];
            source += 3;
            dst[4] = ((f32 *)source)[0];
            dst[5] = ((f32 *)source)[1];
            dst[6] = ((f32 *)source)[2];
            source += 3;
            *(s32 *)(dst + 7) = *source++;
        } while (i < D_002220D4);
    }
}
