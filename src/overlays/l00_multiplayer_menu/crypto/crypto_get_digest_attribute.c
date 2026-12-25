#include "common.h"
#include "names/levels.h"

// Option 1 reads +0x14 and option 0xB reads +0x0->+0x8 of the object at +0x1C into *out; others return 0x2722.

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

/* Writes attribute 1 (+0x14 of the context) or 0xB (the digest size) to out. Returns 0, or
   0x2722 for another attribute. */
s32 crypto_get_digest_attribute(Type1 *operation, s32 attribute, s32 *out) {
    s32 ret = 0;

    if (attribute == 1) {
        *out = operation->context->f14;
    } else if (attribute == 0xB) {
        *out = operation->context->f0->f8;
    } else {
        ret = 0x2722;
    }
    return ret;
}
