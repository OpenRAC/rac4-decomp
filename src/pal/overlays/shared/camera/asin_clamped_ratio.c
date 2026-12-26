/* cflags: -ffast-math -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 fast_asin(f32);

static __inline__ f32 min_f32(f32 a, f32 b) { return a > b ? b : a; }
static __inline__ f32 max_f32(f32 a, f32 b) { return a < b ? b : a; }

f32 asin_clamped_ratio(f32 numerator, f32 denominator)
{
    f32 ratio = numerator / denominator;
    return fast_asin(max_f32(min_f32(ratio, 1.0f), -1.0f));
}
