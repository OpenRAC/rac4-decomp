#include "common.h"
#include "names/levels.h"

// Call `i2d_ASN1_bytes`(arg0, arg1, 0x17, 0).

extern void i2d_ASN1_bytes(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Encodes a UTCTime string (tag 0x17) through the generic byte encoder. */
void i2d_ASN1_UTCTIME(s32 time, s32 pp) {
    i2d_ASN1_bytes(time, pp, 0x17, 0);
}
