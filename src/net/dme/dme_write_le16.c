#include "common.h"
#include "names/net.h"

/* Writes a 16-bit value to out, low byte first. Returns 0, or 2 for a null pointer. */
s32 dme_write_le16(u8 *out, s32 value) {
    u8 high;
    s32 status;
    u16 word = value;

    high = word >> 8;
    status = 2;
    if (out != NULL) {
        out[0] = word;
        status = 0;
        out[1] = high;
    }
    return status;
}
