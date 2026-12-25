#include "common.h"

s32 func_L01_003C9CD8(u8 *a0);

/* Returns 1.0 if the moby is in state 3 and 0.0 otherwise. */
f32 func_L01_003C9CA8(u8 *moby) {
    if (!func_L01_003C9CD8(moby)) {
        return 0.0f;
    }
    return 1.0f;
}
