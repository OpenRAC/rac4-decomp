/* cflags: -G0 */
#include "common.h"

extern void func_01ECD368(s32, s32);

/* Treats client `client` as gone by running the departure handler on it. Returns 1. */
s32 func_01ECF548(s32 conn, s32 a1, s32 client) {
    func_01ECD368(conn, client);
    return 1;
}
