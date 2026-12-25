#include "common.h"
#include "names/levels.h"

// Option 1 writes *value to +0x14 and option 0xB to +0x0->+0x8 of the object at +0x1C; others return 0x2722.

typedef struct Type3 {
    char _p0[0x8];
    s32 f8;
} Type3;

typedef struct Type2 {
    Type3 * f0;
    char _p4[0x14 - 0x4];
    s32 f14;
} Type2;

typedef struct Type1 {
    char _p0[0x1C];
    Type2 * context;
} Type1;

/* Sets attribute 1 (+0x14 of the context) or 0xB (the digest size) from value. Returns 0, or
   0x2722 for another attribute. */
s32 crypto_set_digest_attribute(Type1 *operation, s32 attribute, s32 *value) {
    s32 ret = 0;

    if (attribute == 1) {
        operation->context->f14 = *value;
    } else if (attribute == 0xB) {
        operation->context->f0->f8 = *value;
    } else {
        ret = 0x2722;
    }
    return ret;
}
