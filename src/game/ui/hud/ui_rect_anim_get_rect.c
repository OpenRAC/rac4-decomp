/* C adapted from OpenRAC/rac4-decomp pull request #43 (SCES_532.85 reconstruction of the same routine) */
#include "common.h"
#include "names/game.h"
/* Writes the four values at 0x14 to 0x20 minus the deltas at 4 to 0x10 scaled by the factor at
   0. */
void ui_rect_anim_get_rect(float *arg0, float *arg1, float *arg2, float *arg3, float *arg4) {
    *arg1 = arg0[5] - arg0[1] * arg0[0];
    *arg2 = arg0[6] - arg0[2] * arg0[0];
    *arg3 = arg0[7] - arg0[3] * arg0[0];
    *arg4 = arg0[8] - arg0[4] * arg0[0];
}
