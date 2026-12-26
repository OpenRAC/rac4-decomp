/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct NetContext {
    char _p0[0x14];
    char f14[0x40];
    s32 f54;
} NetContext;
typedef struct NetSocket {
    struct NetSocket *f0;
    struct NetSocket *f4;
    s32 f8;
    s32 handle;
    s32 f10;
    char _p14[0x54 - 0x14];
    struct NetSocket *f54;
    char _p58[0x6C - 0x58];
    s32 f6C;
} NetSocket;

extern NetSocket *net_socket_head[];
extern NetSocket *net_socket_tail[];

s32 net_rpc_close(void *, s32, s32, s32);
s32 net_rpc_socket_control(void *, s32, s32, s32, void *, s32);
void net_free_mp(void *);
s32 net_lock(void);
void net_unlock_mp(void);
NetContext *net_context_get_mp(s32 arg0);
s32 net_return_mp(void *, s32);
NetSocket *net_socket_find(s32);
s32 net_error_to_errno(s32);

/* Shuts down a socket: how 0 stops receiving, 1 stops sending, 2 both. When both directions are
   shut it closes the handle and child handles, unlinks and frees the socket. */
s32 net_socket_shutdown_mp(s32 fd, s32 how) {
    s32 v;
    NetContext *context;
    NetSocket *socket;
    NetSocket *child;
    s32 nonblocking;
    s32 r;
    s32 flags;
    s32 t;
    NetSocket *p;
    NetSocket *q;
    s32 u;

    context = net_context_get_mp(0);
    if (context == NULL) {
        return -1;
    }
    socket = net_socket_find(fd);
    if (socket == NULL) {
        return net_return_mp(context, 9);
    }
    if (how != 2 && how != 0 && how != 1) {
        return net_return_mp(context, 0x16);
    }
    flags = socket->f10;
    nonblocking = flags & 2;
    if (how == 1) {
        socket->f10 = flags | 8;
        if (socket->handle != 0) {
            if (nonblocking) {
                v = how;
                net_rpc_socket_control(context->f14, context->f54, socket->handle, 0x13, &v, 4);
            }
            net_unlock_mp();
            u = 0;
            if (!nonblocking) {
                u = socket->f6C;
            }
            v = u;
            net_rpc_socket_control(context->f14, context->f54, socket->handle, 0x10, &v, 4);
            if (net_lock() < 0) {
                return net_return_mp(context, -1);
            }
        }
        if (!(socket->f10 & 4)) {
            return net_return_mp(context, 0);
        }
    } else if (how == 0) {
        socket->f10 = flags | 4;
        if (socket->handle != 0) {
            net_unlock_mp();
            net_rpc_socket_control(context->f14, context->f54, socket->handle, 0x15, NULL, 0);
            if (net_lock() < 0) {
                return net_return_mp(context, -1);
            }
        }
        if (!(socket->f10 & 8)) {
            return net_return_mp(context, 0);
        }
    }
    r = 0;
    if (socket->handle != 0) {
        if (nonblocking) {
            v = 1;
            net_rpc_socket_control(context->f14, context->f54, socket->handle, 0x13, &v, 4);
        }
        net_unlock_mp();
        t = 0;
        if (!nonblocking) {
            t = socket->f6C;
        }
        r = net_rpc_close(context->f14, context->f54, socket->handle, t);
        if (net_lock() < 0) {
            return net_return_mp(context, -1);
        }
    }
    p = socket->f4;
    if (socket->f0 != NULL) {
        socket->f0->f4 = p;
    } else {
        net_socket_tail[0] = p;
    }
    if (socket->f4 != NULL) {
        socket->f4->f0 = socket->f0;
    } else {
        net_socket_head[0] = socket->f0;
    }
    while ((child = socket->f54) != NULL) {
        socket->f54 = child->f0;
        if (child->handle != 0) {
            net_unlock_mp();
            net_rpc_close(context->f14, context->f54, child->handle, 0);
            if (net_lock() < 0) {
                return net_return_mp(context, -1);
            }
        }
        net_free_mp(child);
    }
    net_free_mp(socket);
    if (nonblocking && r == -500) {
        return net_return_mp(context, 0);
    }
    if (r < 0) {
        return net_return_mp(context, net_error_to_errno(r));
    }
    return net_return_mp(context, 0);
}
