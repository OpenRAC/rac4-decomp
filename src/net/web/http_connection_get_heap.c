/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HttpConnection HttpConnection;
struct HttpConnection {
    char _p0[0x8AB8];
    s32 heap;
};

s32 assert_fail(void *, s32);
extern s32 str_chttp_cpp[];

/* Returns the value at 0x8AB8 of the connection, asserting that it is positive. */
s32 http_connection_get_heap(HttpConnection *connection) {
    if (connection->heap <= 0) {
        assert_fail(str_chttp_cpp, 0x67A);
    }
    return connection->heap;
}
