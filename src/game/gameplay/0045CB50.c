#include "common.h"

extern u8 D_00171B66_[];
#define D_00171B66 (D_00171B66_[0])

/* Returns 1 when the byte at D_00171B66 is nonzero. */
s32 func_0045CB50(void) {
    return D_00171B66 != 0;
}
