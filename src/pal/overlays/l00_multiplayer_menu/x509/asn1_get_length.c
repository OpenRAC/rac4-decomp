#include "common.h"
#include "names/pal/levels.h"

/* Reads a DER length from *pp: 0x80 sets the indefinite flag, else a short or long form value.
   Returns 1, or 0 when the data is too short or the value is too wide or negative. */
s32 asn1_get_length(u8 **cursor, s32 *indefinite, s64 *length_out, s32 remaining) {
    s32 previous = remaining;
    u8 *p = *cursor;
    u64 value = 0;
    u32 header;
    s32 count;
    remaining = (s32)((u32)remaining - 1U);
    if (previous <= 0) goto fail;
    if (*p != 0x80) {
        *indefinite = 0;
        goto decode;
    }
    *indefinite = 1;
    p++;
    goto check;
decode:
    header = *p++;
    count = header & 0x7F;
    if (header & 0x80) {
        if ((u32)count > sizeof(value)) goto fail;
        remaining--;
        if (remaining == -1) goto fail;
        while (count-- > 0) {
            value <<= 8;
            value |= *p++;
            if (--remaining == -1) goto fail;
        }
    } else {
        value = count;
    }
check:
    if ((s64)value >= 0) goto success;
fail:
    return 0;
success:
    *cursor = p;
    *length_out = (s64)value;
    return 1;
}
