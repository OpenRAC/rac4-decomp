/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 command; s32 socket_id; s32 size; s32 fC; s32 f10; s32 flags; s32 _p18[6]; } StreamSendRequest;
typedef struct { char _p0[0x10]; s32 id; } NetSocket;
extern void libc_memset(void *, s32, s32);
/* Queues a list of segments on the socket as command 9. Returns the total size, or 0 when it
   cannot be queued. */
s32 net_queue_stream_send_list(void *a, s32 b, NetSocket *socket, NetTransferList *segments, s32 *flags) {
    StreamSendRequest m;
    *flags = 0;
    libc_memset(&m, 0, sizeof(m));
    m.command = 9;
    m.socket_id = socket->id;
    m.size = segments->total;
    m.flags = *flags;
    return net_queue_record(&m, sizeof(m), segments) ? 0 : segments->total;
}
