/* cflags: -mno-split-addresses */
#include "net_allocator.h"

typedef struct HttpConnection HttpConnection;
struct HttpConnection {
    char _p0[0x138];
    s32 f138;
};


/* Frees an HTTP connection back to the heap stored in it. */
void func_01EE9D70(HttpConnection *connection) {
    func_01EF0550(connection->f138, (s32)connection);
}
