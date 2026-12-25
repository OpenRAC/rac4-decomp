#include "common.h"
#include "names/game.h"

/* Swaps the three words pairwise as mask selects: bit 0 swaps a and b, bit 1 b and c, bit 2 c
   and a. */
void swap_color_channel_words(s32 *a, s32 *b, s32 *c, s32 mask) {
    s32 t;

    if (mask & 1) {
        t = *a;
        *a = *b;
        *b = t;
    }
    if (mask & 2) {
        t = *b;
        *b = *c;
        *c = t;
    }
    if (mask & 4) {
        t = *c;
        *c = *a;
        *a = t;
    }
}
