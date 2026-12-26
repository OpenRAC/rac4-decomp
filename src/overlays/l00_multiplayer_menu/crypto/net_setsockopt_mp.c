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
    char _p18[0x64 - 0x18];
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} NetSocket;

typedef struct TimeValue {
    s64 f0;
    s64 f8;
} TimeValue;

s64 func_0012EF00(s64, s64);
s32 net_rpc_socket_control(void *, s32, s32, s32, void *, s32);
s32 net_lock(void);
void net_unlock_mp(void);
NetContext *net_context_get_mp(s32 arg0);
s32 net_return_mp(void *, s32);
NetSocket *net_socket_find(s32);
void net_ip_to_sockaddr_mp(void *, void *);
s32 net_error_to_errno(s32);
s32 net_socket_ensure_open_mp(NetContext *arg0, NetSocket *arg1);

/* Sets a socket option (level 0xFFFF, 6 or 0): stores buffer sizes, the nonblocking flag and
   timeouts converted to milliseconds, or forwards the value to the module handle. Returns 0 or
   -1. */
s32 net_setsockopt_mp(s32 fd, s32 level, s32 option, s32 *value, s32 value_length) {
    char b0[0x10];
    char b10[0x10];
    char b20[0x10];
    char b30[0x10];
    char b40[0x10];
    s32 v50;
    NetSocket *socket;
    NetContext *context;
    s32 min_length;
    s32 r;
    s64 t;

    r = -1;
    context = net_context_get_mp(0);
    if (context == NULL) {
        return -1;
    }
    socket = net_socket_find(fd);
    if (socket == NULL) {
        return net_return_mp(context, 9);
    }
    if (level == 0xFFFF) {
        if ((u32)(option - 0x1001) < 2 || option == 0x1009) {
            min_length = 4;
        } else if ((u32)(option - 0x1005) < 2) {
            min_length = 0x10;
        } else {
            return net_return_mp(context, 0x6D);
        }
    } else if (level == 6) {
        if (socket->handle == 0) {
            return net_return_mp(context, 0x6D);
        }
        if ((u32)(socket->f14 - 1) >= 2 || option != 1) {
            return net_return_mp(context, 0x6D);
        }
        min_length = 4;
    } else if (level == 0) {
        if (socket->f14 != 0) {
            return net_return_mp(context, 0x6D);
        }
        if (option == 9) {
            min_length = 4;
        } else if (option == 10) {
            min_length = 4;
        } else if (option == 11) {
            min_length = 4;
        } else if (option == 12) {
            min_length = 8;
        } else if (option == 13) {
            min_length = 8;
        } else {
            return net_return_mp(context, 0x6D);
        }
        r = net_socket_ensure_open_mp(context, socket);
        if (r != 0) {
            return net_return_mp(context, r);
        }
    } else {
        return net_return_mp(context, 0x6D);
    }

    if (value == NULL || value_length < min_length) {
        return net_return_mp(context, 0x16);
    }

    if (level == 0xFFFF) {
        if (option == 0x1001) {
            socket->f70 = *value;
            if (socket->handle != 0) {
                net_rpc_socket_control(context->f14, context->f54, socket->handle, 0xD, &socket->f70, 4);
            }
        } else if (option == 0x1002) {
            socket->f74 = *value;
            if (socket->handle != 0) {
                net_rpc_socket_control(context->f14, context->f54, socket->handle, 0xF, &socket->f74, 4);
            }
        } else if (option == 0x1009) {
            if (*value != 0) {
                socket->f10 |= 2;
            } else {
                socket->f10 &= ~2;
            }
        } else if ((u32)(option - 0x1005) < 2) {
            t = ((TimeValue *)value)->f0 * 1000;
            t += func_0012EF00(((TimeValue *)value)->f8 + 500, 1000);
            min_length = t;
            if (min_length <= 0) {
                min_length = -1;
            }
            if (option == 0x1005) {
                socket->f6C = min_length;
                socket->f68 = min_length;
            } else if (option == 0x1006) {
                socket->f64 = min_length;
            }
        }
    } else {
        net_unlock_mp();
        if (level == 6 && option == 1) {
            v50 = *value != 0;
            r = net_rpc_socket_control(context->f14, context->f54, socket->handle, 3, &v50, 4);
        } else if (level == 0) {
            if (option == 9) {
                net_ip_to_sockaddr_mp(b0, value);
                r = net_rpc_socket_control(context->f14, context->f54, socket->handle, 4, b0, 0x10);
            } else if (option == 10) {
                r = net_rpc_socket_control(context->f14, context->f54, socket->handle, 6, value, min_length);
            } else if (option == 11) {
                r = net_rpc_socket_control(context->f14, context->f54, socket->handle, 8, value, min_length);
            } else if (option == 12) {
                net_ip_to_sockaddr_mp(b10, value);
                net_ip_to_sockaddr_mp(b20, value + 1);
                r = net_rpc_socket_control(context->f14, context->f54, socket->handle, 0xA, b10, 0x20);
            } else if (option == 13) {
                net_ip_to_sockaddr_mp(b30, value);
                net_ip_to_sockaddr_mp(b40, value + 1);
                r = net_rpc_socket_control(context->f14, context->f54, socket->handle, 0xB, b30, 0x20);
            }
        }
        if (net_lock() < 0) {
            return net_return_mp(context, -1);
        }
        if (r < 0) {
            return net_return_mp(context, net_error_to_errno(r));
        }
    }
    return net_return_mp(context, 0);
}
