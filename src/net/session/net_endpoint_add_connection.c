#include "common.h"
#include "names/net.h"

/* Links a connection at the head of the endpoint's list. */
void net_endpoint_add_connection(u8 *endpoint, u8 *connection) {
    *(s32 *)(connection + 0x8C) = *(s32 *)(endpoint + 0xC);
    *(s32 *)(endpoint + 0xC) = (s32)connection;
}
