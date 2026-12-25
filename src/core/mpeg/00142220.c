#include "common.h"

/* Returns the first word of the decoder state. */
s32 func_00142220(u8 *mpeg) {
    return **(s32 **)(mpeg + 0x40);
}
