/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

/* Returns the join request size for this much extra data (0x48 more). */
s32 func_01EC54E0(s32 data_size) {
    return data_size + 0x48;
}
