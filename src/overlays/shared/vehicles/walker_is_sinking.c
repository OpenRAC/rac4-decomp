#include "common.h"
#include "names/levels.h"

/* Returns true when the walker has a legs moby, its byte at +0x67 is 0xB and the legs data byte
   at +0x40 is nonzero; the walker then runs the sinking step. */
s32 walker_is_sinking(const u8 *moby, const u8 *vars)
{
    const u8 *legs_vars;
    vars = *(const u8 *const *)(vars + 0x2F4);
    if (vars == NULL)
        return 0;
    if (moby[0x67] != 0xB)
        return 0;
    legs_vars = *(const u8 *const *)(vars + 0xAC);
    return legs_vars[0x40] != 0;
}
