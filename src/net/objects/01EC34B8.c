/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

extern s32 D_00169538[];

/* Returns the global word at 0x169538. */
s32 func_01EC34B8(void) {
    return D_00169538[0];
}
