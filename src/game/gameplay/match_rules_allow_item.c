/* cflags: -mno-split-addresses */
#include "pal/mask_state.h"
#include "names/game.h"
#include "names/resident_data.h"
extern u8 *match_setup;
extern void *match_rules;

/* Tests bit index of a mask in the match rules, for indices below 20; returns 1 for larger ones
   or with no match set up. */
s32 match_rules_allow_item(u32 index)
{
    s32 allowed = 1;

    if (match_setup != NULL) {
        u32 mask = ((PalMaskState *)match_rules)->mask3C;

        if (index < 20) {
            allowed = mask & (allowed << index);
            if (allowed != 0) {
                allowed = 1;
            } else {
                allowed = 0;
            }
        }
    }
    return allowed;
}
