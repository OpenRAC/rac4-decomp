/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"

extern s32 func_01EB6100(void *);
/* Returns the result of func_01EB6100 on the connection's queue at +0x14, or 2 without a
   connection. */
s32 func_01EC22E0(u8 *connection) {
    if (connection == NULL) {
        return 2;
    }
    return func_01EB6100(connection + 0x14);
}
