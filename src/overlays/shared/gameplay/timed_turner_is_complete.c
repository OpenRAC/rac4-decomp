#include "common.h"
#include "names/levels.h"

// Return whether the state byte at +0x20 is 4.
s32 timed_turner_is_complete(u8 *object) {
    return *(u8 *)(object + 0x20) == 4;
}
