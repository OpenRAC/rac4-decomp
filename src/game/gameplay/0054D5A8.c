#include "pal/mask_state.h"
#include "names/resident_data.h"
extern u8 *match_setup;

extern u32 D_002126F4[];

/* Returns bit index of the mask at D_002126F4 as 0 or 1. Returns 1 when `match_setup` is null or
   the index is 20 or more. */
s32 func_0054D5A8(u32 index)
{
    s32 result = 1;

    if (match_setup != NULL) {
        u32 mask = D_002126F4[0];

        if (index < 20) {
            result = mask & (result << index);
            if (result != 0) {
                result = 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}
