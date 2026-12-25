#include "common.h"
#include "names/game.h"

extern f32 lerp_float(f32 from, f32 to, f32 factor);

/* Interpolates between from and to by the factor at +0x1C0 of the moby's pvars. */
f32 func_L15_004E38D8(const u8 *moby, f32 from, f32 to)
{
    const u8 *pvars = *(const u8 *const *)(moby + 0xAC);
    return lerp_float(from, to, *(const f32 *)(pvars + 0x1C0));
}
