/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Reads a little-endian word from source into value. Returns 0, or 2 for a null pointer. */
s32 dme_read_le32(u8 *source, u32 *value) {
    if (source == NULL) {
        return 2;
    }
    if (value == NULL) {
        return 2;
    }
    *value = *source++;
    *value |= *source++ << 8;
    *value |= *source++ << 16;
    *value |= *source++ << 24;
    return 0;
}
