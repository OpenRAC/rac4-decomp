/* RAC3 reference: OpenRAC/rac3-decomp PAL's func_L39_00508B30. */
#include "common.h"

extern u8 D_L00_004A3630[];

/* Return the level's constant through the output slot. */
s32 func_L00_00544940(void **out)
{
    *out = D_L00_004A3630;
    return 1;
}
