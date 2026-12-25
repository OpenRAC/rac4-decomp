#include "common.h"
#include "names/net.h"

/* Returns the low eight bits of a client index, as sent on the wire. */
s32 dme_client_byte(s32 client) {
    return client & 0xFF;
}
