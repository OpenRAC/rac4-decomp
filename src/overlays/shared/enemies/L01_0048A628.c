#include "common.h"
s32 func_L01_0048A3B8(s32, void *, void *);     /* extern */
void *func_L01_00588BC0(s32);                       /* extern */

/* Looks up the moby stored at pvar+0x130 and, if it is in state 1, attaches it as the rider and
   returns 1. */
s32 func_L01_0048A628(s32 moby, void *vars) {
    void *rider;

    rider = func_L01_00588BC0((*(s32 *)((u8 *)(vars) + 0x130)));
    if (rider != NULL) {
        if ((*(u8 *)((u8 *)(rider) + 0x20)) == 1) {
            (*(s8 *)((u8 *)(vars) + 0x1D6)) = 0;
            func_L01_0048A3B8(moby, vars, rider);
            return 1;
        }
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
