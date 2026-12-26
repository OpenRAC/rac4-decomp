/* RAC3 reference: OpenRAC/rac3-decomp PAL's func_L39_00508B30. */
#include "common.h"
#include "names/level_00.h"

extern u8 str_xit[];

/* Return the level's constant through the output slot. */
s32 func_L00_00544940(void **out)
{
    *out = str_xit;
    return 1;
}
