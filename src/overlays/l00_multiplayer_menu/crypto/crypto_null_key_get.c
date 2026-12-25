#include "common.h"
#include "names/levels.h"

// Option 1: clear *out and return 0; any other option returns 0x2722.

/* Sets out to 0 for attribute 1 and returns 0; others return 0x2722. */
s32 crypto_null_key_get(s32 arg0, s32 attribute, s32 *out) {
    s32 ret = 0;

    if (attribute == 1) {
        *out = 0;
    } else {
        ret = 0x2722;
    }
    return ret;
}
