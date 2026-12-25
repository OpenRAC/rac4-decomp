/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 _p18[6]; } Msg_30;
typedef struct { char _p0[0x10]; s32 f10; } Sock;
extern void *libc_memset(void *, s32, s32);
/* Queues size bytes on the socket as command 9 with zero flags. Returns size, or 0 when the
   request cannot be queued. */
s32 net_queue_stream_send(void *a, s32 b, Sock *socket, void *data, s32 size, s32 *flags) {
    Msg_30 m;
    NetTransferList l;
    *flags = 0;
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = data;
    l.v[l.count].n = size;
    l.count++;
    l.total += size;
    libc_memset(&m, 0, sizeof(m));
    m.f0 = 9;
    m.f4 = socket->f10;
    m.f8 = size;
    m.f14 = *flags;
    if (net_queue_record(&m, sizeof(m), &l) != 0) {
        return 0;
    }
    return size;
}
