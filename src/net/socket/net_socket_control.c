/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 _p10[5]; } Msg_24;
typedef struct { char _p0[0x10]; s32 f10; } Sock;
extern void libc_memset(void *, s32, s32);
/* Queues command 13 with an operation and size bytes of data for the socket. Returns the queueing
   status. */
s32 net_socket_control(void *a, s32 b, Sock *socket, s32 operation, void *data, s32 size) {
    Msg_24 m;
    NetTransferList l;
    libc_memset(&m, 0, sizeof(m));
    m.f0 = 13;
    l.count = 0;
    m.f4 = socket->f10;
    l.total = 0;
    m.fC = size;
    m.f8 = operation;
    l.v[l.count].p = data;
    l.v[l.count].n = size;
    l.total += size;
    l.count++;
    return net_queue_record(&m, sizeof(m), &l);
}
