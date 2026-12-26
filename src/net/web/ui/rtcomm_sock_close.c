/* cflags: -mno-split-addresses */
#include "net_transfer_record.h"
#include "names/net.h"

typedef struct {
    u8 pad00[0xC];
    s32 socket;
    NetTransferQueue queue;
    u8 pad28[0x7C - 0x28];
    s32 f7C;
} RtcommSock;

s32 rt_socket_update(void);
s32 rt_socket_close(s32);
s32 dme_heap_free(s32 *);

/* Closes a connection: releases its transfer queue and socket resources and returns 1. */
s32 rtcomm_sock_close(RtcommSock *connection) {
    dme_heap_free(&connection->f7C);
    dme_ring_destroy(&connection->queue);
    rt_socket_close(connection->socket);
    rt_socket_update();
    return 1;
}
