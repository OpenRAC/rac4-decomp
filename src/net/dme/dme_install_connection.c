/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_connections[];

/* Stores a connection in an empty slot. Returns 0, or 0x17 when the slot is taken. */
s32 dme_install_connection(s32 slot, s32 connection)
{
    if (dme_connections[slot] == 0) {
        dme_connections[slot] = connection;
        return 0;
    }
    return 0x17;
}
