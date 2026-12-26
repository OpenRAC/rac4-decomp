/* cflags: @divpad */
#include "common.h"
#include "names/pal/levels.h"

extern s32 mp_stats_mode_rating_index(s32 index);
extern f32 func_001364F0(f32);

/* Average five values using the logarithm of each adjusted count as its weight. */
s32 mp_skill_average_rating(const s32 *stats)
{
    f32 weighted = 0.0f;
    f32 weights = weighted;
    s32 index = 0;

    do {
        u32 offset = mp_stats_mode_rating_index(index) * sizeof(s32);
        const s32 *pair = (const s32 *)(offset + (u32)stats);
        f32 weight = func_001364F0((f32)(pair[1] + 10));
        weights += weight;
        weighted += (f32)pair[0] * weight;
        ++index;
    } while (index < 5);

    return (s32)(weighted / weights);
}
