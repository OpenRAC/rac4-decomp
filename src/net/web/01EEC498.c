/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct HttpConnection HttpConnection;
struct HttpConnection {
    char _p0[0x8AB8];
    s32 f8AB8;
};

s32 assert_fail(void *, s32);
extern s32 D_0019B870[];

/* Returns the value at 0x8AB8 of the connection, asserting that it is positive. */
s32 func_01EEC498(HttpConnection *connection) {
    if (connection->f8AB8 <= 0) {
        assert_fail(D_0019B870, 0x67A);
    }
    return connection->f8AB8;
}
