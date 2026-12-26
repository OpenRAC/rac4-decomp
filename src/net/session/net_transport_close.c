/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 socket;
    char _p4[0xC];
    s32 address_query;
};

s32 rt_socket_cleanup();
s32 rt_socket_close(s32);
s32 dme_heap_free(void *);
s32 net_address_query_destroy(s32);

/* Closes the transport's socket, frees its two buffers and the object at +0x10, and returns 0. */
s32 net_transport_close(Type1 *transport) {
    s32 temp_v1;

    rt_socket_close(transport->socket);
    dme_heap_free((void *)((u8 *)transport + 0x58));
    dme_heap_free((void *)((u8 *)transport + 0x5C));
    temp_v1 = transport->address_query;
    if (temp_v1 != 0) {
        net_address_query_destroy(temp_v1);
        transport->address_query = 0;
    }
    rt_socket_cleanup();
    return 0;
}
