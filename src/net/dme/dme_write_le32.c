/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Writes a 32-bit value to out, low byte first. Returns 0, or 2 for a null pointer. */
s32 dme_write_le32(u8 *out, u32 value) {
    if (out == 0) {
        return 2;
    }
    *out++ = value;
    *out++ = value >> 8;
    *out++ = value >> 16;
    *out = value >> 24;
    return 0;
}
