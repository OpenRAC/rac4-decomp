#include "common.h"
#include "names/levels.h"

// Return whether the state byte at +0x20 is 1.
s32 moby_is_state_1(u8 *object) {
    return *(u8 *)(object + 0x20) == 1;
}
