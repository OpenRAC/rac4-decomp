/* cflags: -O2 -G8 -mno-split-addresses -malign-jumps=3 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_connections[];

/* Returns the connection in the given slot, or null when the index is not one of the four. */
s32 dme_connection_at(u32 slot) {
    u32 byte_offset = slot * sizeof(s32);
    if (slot >= 4) return 0;
    return *(s32 *)((u8 *)dme_connections + byte_offset);
}
