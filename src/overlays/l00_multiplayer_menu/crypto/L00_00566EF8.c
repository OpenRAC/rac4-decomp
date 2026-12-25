/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct ChildSocket {
    struct ChildSocket *next;
    s32 f4;
    s32 f8;
    s32 fC;
} ChildSocket;

typedef struct NetContext {
    u8 pad0[0x14];
    u8 f14[0x40];
    s32 f54;
} NetContext;

typedef struct Socket {
    u8 pad0[0xC];
    s32 fC;
    s32 f10;
    u8 pad14[0x40];
    ChildSocket *f54;
    s32 f58;
    ChildSocket *f5C;
} Socket;

s32 func_1E9BCE8(void *, s32, s32, s32);
s32 func_L00_00566950(void);
void net_unlock_mp(void);
NetContext *net_context_get_mp(s32);
s32 net_return_mp(NetContext *, s32);
Socket *func_L00_00566C80(s32);
s32 func_L00_00566D60(s32);

/* Sends RPC command 15 with code `code` to the socket and each of its child sockets (probably an
   abort); marks a socket that has no module handle instead. Returns 0 or -1. */
s32 func_L00_00566EF8(s32 fd, s32 code) {
    NetContext *context;
    Socket *socket;
    ChildSocket *node;
    s32 ret;

    context = net_context_get_mp(0);
    if (context == NULL) {
        return -1;
    }
    socket = func_L00_00566C80(fd);
    if (socket == NULL) {
        return net_return_mp(context, 9);
    }
    if (socket->fC != 0) {
        net_unlock_mp();
        ret = func_1E9BCE8(context->f14, context->f54, socket->fC, code);
        if (func_L00_00566950() < 0) {
            return net_return_mp(context, -1);
        }
        if (ret < 0) {
            return net_return_mp(context, func_L00_00566D60(ret));
        }
    } else {
        socket->f10 |= 1;
    }
    for (node = socket->f54; node != NULL; node = node->next) {
        if (node->fC != 0) {
            net_unlock_mp();
            func_1E9BCE8(context->f14, context->f54, node->fC, code);
            if (func_L00_00566950() < 0) {
                return net_return_mp(context, -1);
            }
        }
    }
    for (node = socket->f5C; node != NULL; node = node->next) {
        if (node->fC != 0) {
            net_unlock_mp();
            func_1E9BCE8(context->f14, context->f54, node->fC, code);
            if (func_L00_00566950() < 0) {
                return net_return_mp(context, -1);
            }
        }
    }
    net_return_mp(context, 0);
    return 0;
}
