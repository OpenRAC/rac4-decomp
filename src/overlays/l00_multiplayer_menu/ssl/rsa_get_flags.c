#include "common.h"
#include "names/levels.h"

// Return +0x14, or 0 for a null object.

typedef struct Type1 {
    char _p0[0x14];
    s32 f14;
} Type1;

/* Returns the flags of an RSA key, or 0 for a null pointer. */
s32 rsa_get_flags(Type1 *arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return arg0->f14;
}
