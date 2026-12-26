#include "common.h"
#include "names/levels.h"

// Return whether the type halfword at +0xBC is 0xCBE.
s32 moby_is_class_0cbe(u8 *object) {
    return *(s16 *)(object + 0xBC) == 0xCBE;
}
