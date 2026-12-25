/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 _p18[6]; } Msg_30;
typedef struct { char _p0[0x10]; s32 f10; } Sock;
extern void libc_memset(void *, s32, s32);
/* Queues a list of segments on the socket as command 9. Returns the total size, or 0 when it
   cannot be queued. */
s32 func_01E9CFD0(void *a, s32 b, Sock *socket, NetTransferList *segments, s32 *flags) {
    Msg_30 m;
    *flags = 0;
    libc_memset(&m, 0, sizeof(m));
    m.f0 = 9;
    m.f4 = socket->f10;
    m.f8 = segments->total;
    m.f14 = *flags;
    return net_queue_record(&m, sizeof(m), segments) ? 0 : segments->total;
}
