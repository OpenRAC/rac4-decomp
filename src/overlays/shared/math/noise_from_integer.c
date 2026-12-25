#include "common.h"
#include "names/levels.h"

/* Returns a repeatable pseudo-random value between -1 and 1 for an integer seed. */
f32 noise_from_integer(s32 seed) {
    s32 hash;

    hash = (seed << 0xD) ^ seed;
    return 1.0f - ((f32) (((hash * ((hash * hash * 0x3D73) + 0xC0AE5)) + 0x5208DD0D) & 0x7FFFFFFF) * 9.313226e-10f);
}
