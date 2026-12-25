/* cflags: @ee29 -O2 -G8 */
#include "common.h"

/* NTSC-U port of matched PAL func_L01_003CD5D0 in
 * src/pal/overlays/shared/effects/L01_003CD5D0.c at OpenRAC 3181de05. */
extern u8 D_00390450[];
extern void *D_00220B70;

/* Returns whether the entry for index is unmarked; 0 when there is no manager object. */
s32 func_L01_003CD2E8(s32 index) {
    if (D_00220B70 != NULL) {
        return D_00390450[index] == 0;
    }
    return 0;
}
