#include "common.h"

/* Returns 1 if the second word of the decoder state is zero, else 0. */
s32 func_00142230(u8 *mpeg) {
    return *(u32 *)(*(u8 **)(mpeg + 0x40) + 4) == 0;
}
