/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Writes a DER length at *pp: one byte up to 127, else 0x80 plus the byte count and the
   big-endian bytes. */
void asn1_put_length(u8 **pp, s32 length) {
    u8 *p = *pp;
    s32 i;
    s32 remaining;

    if (length <= 127) {
        *(p++) = (u8)length;
    } else {
        remaining = length;
        for (i = 0; remaining > 0; i++) {
            remaining >>= 8;
        }
        *(p++) = i | 0x80;
        remaining = i;
        while (i-- > 0) {
            p[i] = length & 0xff;
            length >>= 8;
        }
        p += remaining;
    }
    *pp = p;
}
