#include "common.h"
#include "names/levels.h"

// Call `i2d_ASN1_bytes`(arg0, arg1, +0x4, 0).

typedef struct Type1 {
    char _p0[0x4];
    s32 f4;
} Type1;

extern void i2d_ASN1_bytes(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Encodes a string with its own type as the tag. */
void i2d_ASN1_bytes_default(Type1 *string, s32 out) {
    i2d_ASN1_bytes(string, out, string->f4, 0);
}
