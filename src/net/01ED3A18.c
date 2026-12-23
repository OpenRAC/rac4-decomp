/* cflags: -mno-split-addresses */
#include "common.h"

extern u32 D_00169B3C[];

u32 func_01ED3A18(void) {
    return ++D_00169B3C[0];
}
