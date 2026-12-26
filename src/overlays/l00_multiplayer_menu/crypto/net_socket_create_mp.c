/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct NetSocket {
    struct NetSocket *next;
    struct NetSocket *prev;
    s32 descriptor;
    char _pC[0x8];
    s32 type;
    char _p18[0x4C];
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} NetSocket;

extern void *libc_memset(void *, s32, s32);
void *net_context_get_mp(s32);
s32 net_return_mp(void *, s32);
s32 net_fd_alloc(void);
NetSocket *net_malloc(s32);
extern NetSocket *net_socket_head[];
extern NetSocket *net_socket_tail[];

/* Creates a socket for address family 2: type 2 (datagram, stored as 0), 1 or 3. Links a new
   socket record into the list and returns its descriptor, or sets an error and returns -1. */
s32 net_socket_create_mp(s32 family, s32 type) {
    void *context;
    s32 fd;
    NetSocket *socket;

    context = net_context_get_mp(0);
    if (context == 0) {
        return -1;
    }
    if (family != 2) {
        return net_return_mp(context, 0x60);
    }
    fd = net_fd_alloc();
    switch (type) {
    case 2:
        type = 0;
        break;
    case 1:
    case 3:
        break;
    default:
        return net_return_mp(context, 0x6B);
    }
    socket = net_malloc(0x78);
    if (socket == 0) {
        return net_return_mp(context, 0xC);
    }
    libc_memset(socket, 0, 0x78);
    socket->descriptor = fd;
    socket->type = type;
    socket->f64 = -1;
    socket->f68 = -1;
    socket->f6C = -1;
    socket->f70 = -1;
    socket->f74 = -1;
    socket->next = net_socket_head[0];
    if (net_socket_head[0] != 0) {
        net_socket_head[0]->prev = socket;
    } else {
        net_socket_tail[0] = socket;
    }
    net_socket_head[0] = socket;
    socket->prev = 0;
    net_return_mp(context, 0);
    return fd;
}
