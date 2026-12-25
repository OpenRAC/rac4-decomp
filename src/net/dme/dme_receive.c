/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x46C]; s32 f46C; } Obj;
extern s32 D_001B1E28[];
s32 dme_dispatch(Obj *, s32, s32, s32, s32, s32);
/* Dispatches received data and records the result for the connection slot. */
void dme_receive(s32 index, Obj *connection, s32 client, s32 data, s32 size) {
    s32 result = dme_dispatch(connection, index, client, data, size, 0);
    if (connection != 0) {
        D_001B1E28[connection->f46C] = result;
    }
}
