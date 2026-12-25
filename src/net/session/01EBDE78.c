/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; char _p4[0x10]; s32 f14; char _p18[0xC]; s32 f24; } Ctx;
/* Writes the first word of one of a connected connection's two queues (which: 0 or 1), probably
   its size, to *out_size. */
s32 func_01EBDE78(s32 endpoint, Ctx *connection, s32 which, s32 *out_size) {
    *out_size = 0;
    if (endpoint == 0) {
        return 0xD2F2;
    }
    if (connection == 0) {
        return 0xD2F3;
    }
    if (connection->f0 != 0xD) {
        return 0xD2F3;
    }
    if (which == 0) {
        *out_size = connection->f14;
        return 0;
    }
    if (which == 1) {
        *out_size = connection->f24;
        return 0;
    }
    return 2;
}
