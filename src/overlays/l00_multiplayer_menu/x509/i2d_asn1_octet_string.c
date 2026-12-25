#include "common.h"
#include "names/levels.h"

s32 i2d_ASN1_bytes();

/* Encodes an OCTET STRING (tag 4) through the generic byte encoder and returns the length. */
s32 i2d_ASN1_OCTET_STRING(s32 string, s32 pp) {
    return i2d_ASN1_bytes(string, pp, 4, 0);
}
