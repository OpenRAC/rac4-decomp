#include "common.h"
#include "names/core.h"

/* Returns the first word of the decoder state. */
s32 mpeg_is_end(u8 *mpeg) {
    return **(s32 **)(mpeg + 0x40);
}
