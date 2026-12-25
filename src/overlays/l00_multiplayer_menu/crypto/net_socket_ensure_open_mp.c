/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct NetContext {
    char _p0[0x14];
    char f14[0x40];
    s32 f54;
} NetContext;
typedef struct Socket {
    char _p0[0xC];
    s32 fC;
    char _p10[0x4];
    s32 f14;
    s32 f18;
    char f1C[0x10];
    s32 f2C;
} Socket;

extern void *libc_memset(void *, s32, s32);
s32 func_01E9BAE0(void *, s32, s32, s32);
s32 func_1E9BA68(void *, s32, void *);
s32 net_return_mp(void *, s32);
s32 func_L00_00566D60(s32);
s32 net_socket_apply_options_mp(void *, void *);

/* Creates and opens the module handle of a datagram or unopened socket if it has none yet.
   Returns 0 or an error code. */
s32 net_socket_ensure_open_mp(NetContext *context, Socket *socket) {
    s32 result;

    if (socket->fC != 0) {
        return 0;
    }
    if (socket->f14 != 0 && socket->f14 != 3) {
        return 0x80;
    }
    libc_memset(socket->f1C, 0, 0x10);
    socket->f2C = 0;
    if (socket->f18 == 0) {
        socket->f18 = -1;
    }
    result = func_1E9BA68(context->f14, context->f54, &socket->f14);
    if (result <= 0) {
        return func_L00_00566D60(result);
    }
    socket->fC = result;
    result = net_socket_apply_options_mp(context, socket);
    if (result < 0) {
        return net_return_mp(context, func_L00_00566D60(result));
    }
    result = func_01E9BAE0(context->f14, context->f54, socket->fC, -1);
    if (result < 0) {
        return func_L00_00566D60(result);
    }
    return 0;
}
