/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
#include "names/net.h"

typedef struct NetContext {
    char _p0[0x14];
    char f14[0x40];
    s32 f54;
} NetContext;
typedef struct NetSocket {
    char _p0[0xC];
    s32 handle;
    s32 f10;
    s32 f14;
    s32 f18;
    char f1C[0x10];
    s32 f2C;
    char _p30[0x38];
    s32 f68;
    s32 f6C;
} NetSocket;
typedef struct SocketAddress {
    u8 f0;
    u8 family;
    u16 port;
    char ip_address[1];
} SocketAddress;

s32 net_rpc_connect(void *, s32, s32, s32);
s32 net_rpc_close(void *, s32, s32, s32);
s32 func_1E9BA68(void *, s32, void *);
extern s32 net_lock(void);
extern void net_unlock_mp(void);
extern NetContext *net_context_get_mp(s32 arg0);
s32 net_return_mp(void *, s32);
NetSocket *net_socket_find(s32);
void net_ip_to_sockaddr_mp(void *, void *);
s32 net_port_to_wire_mp(u16);
s32 net_error_to_errno(s32);
s32 net_socket_apply_options_mp(void *, void *);

/* Connects a socket to the 16-byte address in address: converts IP and port, recreates the module
   handle and opens it, mapping failures to socket error codes. */
s32 net_socket_connect_mp(s32 fd, SocketAddress *address, s32 address_length) {
    NetContext *context;
    NetSocket *socket;
    s32 result;
    s32 nonblocking;

    context = net_context_get_mp(0);
    if (context == NULL) {
        return -1;
    }
    socket = net_socket_find(fd);
    if (socket == NULL) {
        return net_return_mp(context, 9);
    }
    if (address_length != 0x10) {
        return net_return_mp(context, 0x16);
    }
    if (address->family != 2) {
        return net_return_mp(context, 0x6A);
    }
    net_ip_to_sockaddr_mp(socket->f1C, address->ip_address);
    socket->f2C = net_port_to_wire_mp(address->port);
    if (socket->f18 == 0) {
        socket->f18 = -1;
    }
    if (socket->handle != 0) {
        if (socket->f14 == 1) {
            return net_return_mp(context, 0x78);
        }
        if (socket->f14 > 0) {
            if (socket->f14 < 4) {
            net_unlock_mp();
            net_rpc_close(context->f14, context->f54, socket->handle, socket->f6C);
            socket->handle = 0;
            if (net_lock() < 0) {
                return net_return_mp(context, -1);
            }
            }
        }
    }
    nonblocking = socket->f10 & 2;
    net_unlock_mp();
    result = func_1E9BA68(context->f14, context->f54, &socket->f14);
    if (net_lock() < 0) {
        return net_return_mp(context, -1);
    }
    if (result <= 0) {
        return net_return_mp(context, net_error_to_errno(result));
    }
    if (socket->f10 & 1) {
        return net_return_mp(context, 0x71);
    }
    socket->handle = result;
    result = net_socket_apply_options_mp(context, socket);
    if (result < 0) {
        return net_return_mp(context, net_error_to_errno(result));
    }
    net_unlock_mp();
    result = net_rpc_connect(context->f14, context->f54, socket->handle, nonblocking ? 0 : socket->f68);
    if (net_lock() < 0) {
        return net_return_mp(context, -1);
    }
    if (nonblocking && result == -0x1F4) {
        return net_return_mp(context, 0x77);
    }
    if (result < 0) {
        return net_return_mp(context, net_error_to_errno(result));
    }
    return net_return_mp(context, 0);
}
