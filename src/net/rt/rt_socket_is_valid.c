#include "common.h"
#include "names/net.h"

typedef struct NetHandlePrefix {
    u32 allocated;
    u32 opened;
    u32 opaque8;
    u32 kind;
} NetHandlePrefix;

/* Returns 1 for an allocated, open socket with a mode from 0 to 3, otherwise 0. */
s32 rt_socket_is_valid(const NetHandlePrefix *socket)
{
    if (socket && socket->allocated && socket->opened && socket->kind < 4u)
        return 1;
    return 0;
}
