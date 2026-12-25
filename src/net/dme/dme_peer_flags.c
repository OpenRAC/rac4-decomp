/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
// Clears the halfword at flags and sets flag bits from kind (0x10 -> 0x2000, 0x40 -> 0x4000, 0x80 -> 0x1000); returns 0, or 0x17 when flags is null.
s32 dme_peer_flags(s8 kind, u16 *flags) {
    s32 result;
    s32 kind_80;
    s32 kind_10;
    s32 kind_40;

    result = 0x17;
    kind_10 = kind & 0x10;
    kind_40 = kind & 0x40;
    kind_80 = kind & 0x80;
    if (flags != NULL) {
        *flags = 0;
        if (kind_10) {
            *flags = 0x2000;
        }
        if (kind_40) {
            *flags |= 0x4000;
        }
        if (kind_80) {
            *flags |= 0x1000;
        }
        result = 0;
    }
    return result;
}
