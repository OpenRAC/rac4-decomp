#include "common.h"
#include "names/levels.h"

// Options 1 and 5-8 return 0; any other option returns 0x2722.

/* Returns 0 for the size attributes 1 and 5 to 8 without storing a value, else 0x2722. */
s32 crypto_null_cipher_set(s32 arg0, s32 attribute) {
    s32 ret = 0;

    if (attribute != 1 && attribute != 5 && attribute != 6 && attribute != 8 && attribute != 7) {
        ret = 0x2722;
    }
    return ret;
}
