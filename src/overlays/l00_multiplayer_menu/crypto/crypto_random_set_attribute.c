#include "common.h"
#include "names/levels.h"

// Option 0xC: write *value to +0x14 of the object at +0x0; any other option returns 0x2722.

typedef struct Type2 {
    char _p0[0x14];
    s32 f14;
} Type2;

typedef struct Type1 {
    Type2 * f0;
} Type1;

/* Sets attribute 0xC of the random generator (+0x14) from value; other attributes return 0x2722. */
s32 crypto_random_set_attribute(Type1 *operation, s32 attribute, s32 *value) {
    s32 ret = 0;

    if (attribute == 0xC) {
        operation->f0->f14 = *value;
    } else {
        ret = 0x2722;
    }
    return ret;
}
