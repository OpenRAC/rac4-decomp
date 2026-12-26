#include "common.h"
#include "names/levels.h"

// Option 1 reads +0x14 and option 0xB reads +0x0->+0x8 of the object at +0x1C into *out; others return 0x2722.

typedef struct DigestInfo {
    char _p0[0x8];
    s32 digest_size;
} DigestInfo;

typedef struct DigestState {
    DigestInfo * info;
    char _p4[0x14 - 0x4];
    s32 f14;
} DigestState;

typedef struct CryptoOperation {
    char _p0[0x1C];
    DigestState * context;
} CryptoOperation;

/* Writes attribute 1 (+0x14 of the context) or 0xB (the digest size) to out. Returns 0, or
   0x2722 for another attribute. */
s32 crypto_get_digest_attribute(CryptoOperation *operation, s32 attribute, s32 *out) {
    s32 ret = 0;

    if (attribute == 1) {
        *out = operation->context->f14;
    } else if (attribute == 0xB) {
        *out = operation->context->info->digest_size;
    } else {
        ret = 0x2722;
    }
    return ret;
}
