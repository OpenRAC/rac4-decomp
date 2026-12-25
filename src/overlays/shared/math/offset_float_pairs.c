/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

/* Adds dx to the first and dy to the second float of each of count pairs. */
void offset_float_pairs(s32 unused, s32 count, void *pairs, f32 dx, f32 dy) {
    s32 left;
    void *pair;
    left = count;
    pair = pairs;
    if (left > 0) {
        do {
            left = left - 1;
            *(f32 *)((u8 *)pair + 0) = (f32)(*(f32 *)((u8 *)pair + 0) + dx);
            *(f32 *)((u8 *)pair + 4) = (f32)(*(f32 *)((u8 *)pair + 4) + dy);
            pair = (void *)((unsigned char *)pair + 8);
        } while (left != 0);
    }
}
