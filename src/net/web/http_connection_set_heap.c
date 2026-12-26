/* cflags: -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
/* Stores a value at 0x8AB8 of the connection. */
void http_connection_set_heap(void *connection, s32 value)
{
    *(s32 *)((u8 *)connection + 35512) = value;
}
