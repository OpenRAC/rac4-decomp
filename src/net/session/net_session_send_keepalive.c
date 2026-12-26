/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { s32 endpoint; char _p4[0x1A4]; u32 keepalives_sent; s32 last_keepalive_time[4]; s32 broadcast_enabled; } Conn_1c0;
extern s32 net_clock_elapsed_ms(s32 *, u32 *);
extern u16 net_make_message_header(s32, s32);
extern s32 net_endpoint_broadcast(s32, s32, IovList *);
extern void net_clock_get(s32 *);
/* While flag +0x1BC is set, broadcasts a 2-byte message every 500 ms or more, at most 10 times. */
s32 net_session_send_keepalive(Conn_1c0 *session) {
    IovList spans;
    u32 elapsed[1];
    u16 message[1];
    if (session->broadcast_enabled != 0 && session->keepalives_sent < 10) {
        net_clock_elapsed_ms(session->last_keepalive_time, elapsed);
        if (elapsed[0] > 500) {
            message[0] = net_make_message_header(4, 2);
            spans.count = 0;
            spans.total = 0;
            spans.v[spans.count].p = message;
            spans.v[spans.count].n = sizeof(message);
            spans.total += sizeof(message);
            spans.count++;
            net_endpoint_broadcast(session->endpoint, 0, &spans);
            session->keepalives_sent++;
            net_clock_get(session->last_keepalive_time);
        }
    }
    return 0;
}
