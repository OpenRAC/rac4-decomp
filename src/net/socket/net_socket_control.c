/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 command; s32 socket_id; s32 operation; s32 data_size; s32 _p10[5]; } SocketControlRequest;
typedef struct { char _p0[0x10]; s32 id; } NetSocket;
extern void libc_memset(void *, s32, s32);
/* Queues command 13 with an operation and size bytes of data for the socket. Returns the queueing
   status. */
s32 net_socket_control(void *a, s32 b, NetSocket *socket, s32 operation, void *data, s32 size) {
    SocketControlRequest m;
    NetTransferList l;
    libc_memset(&m, 0, sizeof(m));
    m.command = 13;
    l.count = 0;
    m.socket_id = socket->id;
    l.total = 0;
    m.data_size = size;
    m.operation = operation;
    l.v[l.count].p = data;
    l.v[l.count].n = size;
    l.total += size;
    l.count++;
    return net_queue_record(&m, sizeof(m), &l);
}
