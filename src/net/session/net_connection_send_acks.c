/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u8 b[8]; } A8;
typedef struct { u16 n; } Str;
typedef struct { char _p0[8]; A8 address; s32 port; char _p14[0x70]; Str *ack_list; } Peer;
typedef struct { u16 type; u16 data[0x207]; } Msg;
typedef struct { u8 b[16]; } Out;
extern void *libc_memcpy(void *, const void *, u32);
extern s32 rt_socket_send_to(s32, A8, s32, Msg *, s32, Out *);
/* Sends the connection's collected sequence numbers in one acknowledgment datagram and empties
   the list. Returns 3 without a list. */
s32 net_connection_send_acks(s32 *endpoint, Peer *connection) {
    Msg message;
    Out o;
    s32 result;
    if (connection->ack_list == 0) {
        return 3;
    }
    message.type = 0x4000;
    libc_memcpy(message.data, connection->ack_list, connection->ack_list->n * 2 + 2);
    result = rt_socket_send_to(*endpoint, connection->address, connection->port, &message, connection->ack_list->n * 2 + 4, &o);
    connection->ack_list->n = 0;
    return result;
}
