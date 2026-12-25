#include "common.h"
#include "names/levels.h"

// Options 1 and 5-8 clear *out and return 0; others return 0x2722.

/* Sets out to 0 for the size attributes 1 and 5 to 8 and returns 0; others return 0x2722. */
s32 crypto_null_cipher_get(s32 arg0, s32 attribute, s32 *out) {
    s32 ret = 0;

    if (attribute == 1 || attribute == 5 || attribute == 6 || attribute == 8 || attribute == 7) {
        *out = 0;
    } else {
        ret = 0x2722;
    }
    return ret;
}
