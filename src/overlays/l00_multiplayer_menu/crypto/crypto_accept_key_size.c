#include "common.h"
#include "names/levels.h"

/* Accepts attribute 1 without storing anything and returns 0; other attributes return 0x2722. */
s32 crypto_accept_key_size(s32 unused, s32 attribute) {
    s32 ret = 0x2722;
    if ((attribute ^ 1) == 0) {
        ret = 0;
    }
    return ret;
}
