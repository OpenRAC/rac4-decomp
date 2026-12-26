/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct ChildSocket {
    struct ChildSocket *next;
    s32 f4;
    s32 f8;
    s32 module_handle;
} ChildSocket;

typedef struct NetContext {
    u8 pad0[0x14];
    u8 rpc_state[0x40];
    s32 f54;
} NetContext;

typedef struct Socket {
    u8 pad0[0xC];
    s32 module_handle;
    s32 flags;
    u8 pad14[0x40];
    ChildSocket *child_sockets;
    s32 f58;
    ChildSocket *f5C;
} Socket;

s32 func_1E9BCE8(void *, s32, s32, s32);
s32 net_lock(void);
void net_unlock_mp(void);
NetContext *net_context_get_mp(s32);
s32 net_return_mp(NetContext *, s32);
Socket *net_socket_find(s32);
s32 net_error_to_errno(s32);

/* Sends RPC command 15 with code `code` to the socket and each of its child sockets (probably an
   abort); marks a socket that has no module handle instead. Returns 0 or -1. */
s32 net_socket_abort_mp(s32 fd, s32 code) {
    NetContext *context;
    Socket *socket;
    ChildSocket *node;
    s32 ret;

    context = net_context_get_mp(0);
    if (context == NULL) {
        return -1;
    }
    socket = net_socket_find(fd);
    if (socket == NULL) {
        return net_return_mp(context, 9);
    }
    if (socket->module_handle != 0) {
        net_unlock_mp();
        ret = func_1E9BCE8(context->rpc_state, context->f54, socket->module_handle, code);
        if (net_lock() < 0) {
            return net_return_mp(context, -1);
        }
        if (ret < 0) {
            return net_return_mp(context, net_error_to_errno(ret));
        }
    } else {
        socket->flags |= 1;
    }
    for (node = socket->child_sockets; node != NULL; node = node->next) {
        if (node->module_handle != 0) {
            net_unlock_mp();
            func_1E9BCE8(context->rpc_state, context->f54, node->module_handle, code);
            if (net_lock() < 0) {
                return net_return_mp(context, -1);
            }
        }
    }
    for (node = socket->f5C; node != NULL; node = node->next) {
        if (node->module_handle != 0) {
            net_unlock_mp();
            func_1E9BCE8(context->rpc_state, context->f54, node->module_handle, code);
            if (net_lock() < 0) {
                return net_return_mp(context, -1);
            }
        }
    }
    net_return_mp(context, 0);
    return 0;
}
