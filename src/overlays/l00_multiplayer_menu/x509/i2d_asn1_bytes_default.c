#include "common.h"
#include "names/levels.h"

// Call `i2d_ASN1_bytes`(arg0, arg1, +0x4, 0).

typedef struct Asn1String {
    char _p0[0x4];
    s32 type;
} Asn1String;

extern s32 i2d_ASN1_bytes(Asn1String *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Encodes a string with its own type as the tag. */
s32 i2d_ASN1_bytes_default(Asn1String *string, s32 out) {
    return i2d_ASN1_bytes(string, out, string->type, 0);
}
