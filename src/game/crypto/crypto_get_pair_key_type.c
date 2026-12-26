/* RAC3 reference: OpenRAC/rac3-decomp PAL's func_L39_00508B30. */
#include "common.h"
#include "names/game.h"

extern u8 D_L00_003CD1A8[];

/* Return the level's constant through the output slot. */
s32 crypto_get_pair_key_type(void **out)
{
    *out = D_L00_003CD1A8;
    return 1;
}
