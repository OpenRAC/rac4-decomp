/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; char _p4[0x48]; s32 f4C, f50, f54; } Obj;
/* For a connection in state 13, copies the words at +0x50, +0x54 and +0x4C to the output in that
   order. Returns 0, 0xD2F3 for a missing or wrong-state connection, or 2 without an output. */
s32 func_01EC2298(Obj *connection, s32 *out) {
    if (connection == 0) {
        return 0xD2F3;
    }
    if (connection->f0 != 0xD) {
        return 0xD2F3;
    }
    if (out == 0) {
        return 2;
    }
    out[0] = connection->f50;
    out[1] = connection->f54;
    out[2] = connection->f4C;
    return 0;
}
