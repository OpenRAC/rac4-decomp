#include "common.h"
#include "names/levels.h"

// Option 0xC: read +0x14 of the object at +0x0 into *out; any other option returns 0x2722.

typedef struct Type2 {
    char _p0[0x14];
    s32 f14;
} Type2;

typedef struct Type1 {
    Type2 * f0;
} Type1;

/* Reads attribute 0xC of the random generator (+0x14) into out; other attributes return 0x2722. */
s32 crypto_random_get_attribute(Type1 *operation, s32 attribute, s32 *out) {
    s32 ret = 0;

    if (attribute == 0xC) {
        *out = operation->f0->f14;
    } else {
        ret = 0x2722;
    }
    return ret;
}
