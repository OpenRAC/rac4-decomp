#include "common.h"
#include "names/levels.h"
s32 carrier_attach_rider(s32, void *, void *);     /* extern */
void *moby_list_take_stored(s32);                       /* extern */

/* Looks up the moby stored at pvar+0x130 and, if it is in state 1, attaches it as the rider and
   returns 1. */
s32 carrier_take_rider(s32 moby, void *vars) {
    void *rider;

    rider = moby_list_take_stored((*(s32 *)((u8 *)(vars) + 0x130)));
    if (rider != NULL) {
        if ((*(u8 *)((u8 *)(rider) + 0x20)) == 1) {
            (*(s8 *)((u8 *)(vars) + 0x1D6)) = 0;
            carrier_attach_rider(moby, vars, rider);
            return 1;
        }
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
