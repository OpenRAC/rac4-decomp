#include "common.h"
#include "names/net.h"

// Stores the low byte of value through out when out is non-null; returns 0 on success, 2 when out is null.
s32 dme_write_u8(u8 *out, s32 value) {
    u8 byte = value;
    s32 status;

    status = 2;
    if (out != NULL) {
        *out = byte;
        status = 0;
    }
    return status;
}
