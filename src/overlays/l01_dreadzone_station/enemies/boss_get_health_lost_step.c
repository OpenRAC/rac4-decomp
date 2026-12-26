#include "common.h"
#include "names/levels.h"
/* Returns how far down the health at +0x280 of the moby's variables is against its maximum, in
   quarter steps: 0.0, 0.25, 0.5, or 0.75 below 15 percent. */
f32 boss_get_health_lost_step(const u8 *moby)
{
    const u8 *vars = *(const u8 *const *)(moby + 0xAC);
    f32 ratio = *(const f32 *)(vars + 0x280) / (f32) * (const s32 *)(vars + 0x284);
    if (ratio < 0.15f)
        return 0.75f;
    if (ratio < 0.45f)
        return 0.5f;
    if (ratio < 0.75f)
        return 0.25f;
    return 0.0f;
}
