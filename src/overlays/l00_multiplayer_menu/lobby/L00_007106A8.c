/* cflags: -G0 */
#include "common.h"

extern s32 D_003B175C;

/* Returns whether the host slot's last-heard time is not -1. */
s32 func_L00_007106A8(void) {
    return D_003B175C != -1;
}
