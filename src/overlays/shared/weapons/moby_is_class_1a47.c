#include "common.h"
#include "names/levels.h"

// Return whether the type halfword at +0xBC is 0x1A47.
s32 moby_is_class_1a47(u8 *object) {
    return *(s16 *)(object + 0xBC) == 0x1A47;
}
