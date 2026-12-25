#include "common.h"
#include "names/net.h"

/* Writes a 16-bit value to out, high byte first. Returns 0, or 2 for a null pointer. */
s32 dme_write_be16(u8 *out, s32 value) {
    u16 word = value;
    u8 high = word >> 8;
    s32 status;

    status = 2;
    if (out != NULL) {
        out[0] = high;
        status = 0;
        out[1] = word;
    }
    return status;
}
