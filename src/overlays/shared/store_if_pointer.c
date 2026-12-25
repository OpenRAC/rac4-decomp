#include "common.h"
#include "names/levels.h"

/* Store a 32-bit value through a pointer argument when the sign-extended low word of the second argument is non-zero. */
void store_if_pointer(s32 value, s64 destination) {
    s32 *out;

    out = (s32 *) (s32) destination;
    if (out != 0) {
        *out = value;
    }
}
