/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Reads a little-endian halfword from source into value. Returns 0, or 2 for a null pointer. */
s32 dme_read_le16(u8 *source, u16 *value) {
    if (source == NULL) {
        return 2;
    }
    if (value == NULL) {
        return 2;
    }
    *value = source[0];
    *value |= source[1] << 8;
    return 0;
}
