#include "common.h"
#include "names/pal/levels.h"
typedef long long s128;
extern s32 cell_list_pick_best(s128, void *, s128, s128 *, s128 *, void *);

/* Picks a point from a cell list for two mobys, using both positions and the second one's
   rotation. Returns 0 when either moby is missing. */
s32 cell_list_pick_best_for_mobys(void *from_moby, void *list, void *target_moby, s128 *output, void *weights)
{
    s128 angles;
    if (!from_moby || !target_moby)
        return 0;
    angles = *(s128 *)((u8 *)target_moby + 0xF0);
    return cell_list_pick_best(*(s128 *)((u8 *)from_moby + 0x10), list,
                           *(s128 *)((u8 *)target_moby + 0x10), &angles,
                           output, weights);
}
