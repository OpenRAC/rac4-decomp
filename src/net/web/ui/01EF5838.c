/* cflags: -mno-split-addresses */
#include "net_transfer_record.h"
#include "names/net.h"

typedef struct {
    u8 pad00[0xC];
    s32 fC;
    NetTransferQueue queue;
    u8 pad28[0x7C - 0x28];
    s32 f7C;
} Context;

s32 func_01EA7538(void);
s32 rt_socket_close(s32);
s32 dme_heap_free(s32 *);

/* Closes a connection: releases its transfer queue and socket resources and returns 1. */
s32 func_01EF5838(Context *connection) {
    dme_heap_free(&connection->f7C);
    func_01EA6D00(&connection->queue);
    rt_socket_close(connection->fC);
    func_01EA7538();
    return 1;
}
