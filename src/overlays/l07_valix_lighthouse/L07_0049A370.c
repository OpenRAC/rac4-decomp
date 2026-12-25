#include "common.h"

/* Returns whether the float at +0x20 of the object's pvars, probably how far it is extended, is
   exactly 1. */
s32 func_L07_0049A370(const u8 *moby)
{
    const u8 *vars = *(const u8 *const *)(moby + 0xAC);
    return *(const f32 *)(vars + 0x20) == 1.0f;
}
