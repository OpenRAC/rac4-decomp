#include "common.h"
#include "names/net.h"

/* Returns the connection's state. */
s32 http_connection_get_state(void *connection) {
    return *(s32 *)((u8 *)connection + 4);
}
