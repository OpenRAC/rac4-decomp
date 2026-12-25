#include "common.h"
#include "vu0.h"

extern s32 D_0023F674[];
extern u8 D_003B40B0[];
extern vu0_q D_003B40F0[];
extern s32 D_0022FEA4[];
extern vu0_q D_0021E2F0[1];
extern vu0_q D_0021E310[1];
extern vu0_q D_0021E330[1];
vu0_q *D_0021E300 = D_0021E2F0;
vu0_q *D_0021E320 = D_0021E310;
vu0_q *D_0021E340 = D_0021E330;

/* Copies the start point that belongs to the current step into the table entry, then selects and returns that table.
 * The one-pass loop keeps the address of the entry in front of the load, as on the disc. */
s32 func_L01_0052E790(void)
{
    s32 step = D_0023F674[0];
    vu0_q *from;
    vu0_q *to;
    vu0_q start;

    if (step >= 0x834) {
        from = D_0021E340;
    } else {
        from = D_0021E300;
        if (step >= 0x60E) {
            from = D_0021E320;
            /* FAKEMATCH: a dead store. jump.c turns an arm of one single load into a movz; the disc has the branch. */
            step = 0;
        }
    }
    to = D_003B40F0;
    do {
        start = *from;
    } while (0);
    *to = start;
    return D_0022FEA4[0] = (s32)D_003B40B0;
}
