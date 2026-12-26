/* cflags: -mno-split-addresses */
#include "net_allocator.h"
#include "names/net.h"

typedef struct HttpConnection HttpConnection;
struct HttpConnection {
    char _p0[0x138];
    s32 heap;
};


/* Frees an HTTP connection back to the heap stored in it. */
void http_connection_free(HttpConnection *connection) {
    heap_free(connection->heap, (s32)connection);
}
