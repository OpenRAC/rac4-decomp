#include "common.h"
#include "names/levels.h"

/* Reads a DER length from *pp: 0x80 sets the indefinite flag, else a short or long form value.
   Returns 1, or 0 when the data is too short or the value is too wide or negative. C adapted from rac3-decomp's func_L39_004F9F38. */
s32 asn1_get_length(u8 **pp, s32 *indefinite, long *length_out, s32 bytes_left) {
    u8 *p;
    long value;
    s32 byte_count;
    s32 c;
    s32 c2;
    long c3;

    p = *pp;
    value = 0;
    if (bytes_left-- <= 0) {
        return 0;
    }
    c = *p;
    if (c == 0x80) {
        *indefinite = 1;
        p++;
        goto done;
    }
    *indefinite = 0;
    c2 = *p++;
    byte_count = c2 & 0x7F;
    if (c2 & 0x80) {
        if ((u32)byte_count >= 9) {
            return 0;
        }
        bytes_left--;
        if (bytes_left == -1) {
            return 0;
        }
        if (byte_count-- > 0) {
            do {
                value <<= 8;
                c3 = *p++;
                value |= c3;
                bytes_left--;
                if (bytes_left == -1) {
                    return 0;
                }
            } while (byte_count-- > 0);
        }
    } else {
        value = byte_count;
    }
done:
    if (value >= 0) {
        *pp = p;
        *length_out = value;
        return 1;
    }
    return 0;
}
