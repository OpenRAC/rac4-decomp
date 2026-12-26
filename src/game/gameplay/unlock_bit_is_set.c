#include "pal/mask_state.h"
#include "names/game.h"
#include "names/resident_data.h"
extern u8 *match_setup;

extern u32 unlock_bit_flags[];

/* Returns bit index of the mask at `unlock_bit_flags` as 0 or 1. Returns 1 when `match_setup` is null or
   the index is 20 or more. */
s32 unlock_bit_is_set(u32 index)
{
    s32 result = 1;

    if (match_setup != NULL) {
        u32 mask = unlock_bit_flags[0];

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
