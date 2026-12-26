#include "common.h"
#include "names/levels.h"

extern u32 net_file_request_get_index(const u8 *node);
extern void net_file_request_reset(u8 *node, u32 kind);

/* Resets a file request and pushes it back on the pool's free list. */
void net_file_request_release(u8 *pool, u8 *request)
{
    u32 index = net_file_request_get_index(request);
    net_file_request_reset(request, index);
    *(u8 **)(request + 0xD4) = *(u8 **)(pool + 8);
    *(u8 **)(pool + 8) = request;
}
