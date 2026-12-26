#include "common.h"
#include "names/levels.h"

// Return the 64-bit value at +0x88.
s64 rc2_get_effective_key_bits(u8 *object) {
    return *(s64 *)(object + 0x88);
}
