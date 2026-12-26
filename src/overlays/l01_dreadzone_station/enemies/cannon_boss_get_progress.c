#include "common.h"
#include "names/levels.h"

/* Returns the boss's progress by the share of health left: 0.66 below 0.33, 0.33 below 0.75,
   else 0. */
f32 cannon_boss_get_progress(const u8 *moby)
{
    const u8 *vars = *(const u8 *const *)(moby + 0xAC);
    f32 health_ratio = *(const f32 *)(vars + 0x280) / (f32) * (const s32 *)(vars + 0x284);
    if (health_ratio < 0.33f)
        return 0.66f;
    if (health_ratio < 0.75f)
        return 0.33f;
    return 0.0f;
}
