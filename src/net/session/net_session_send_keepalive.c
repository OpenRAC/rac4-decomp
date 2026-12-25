/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { s32 f0; char _p4[0x1A4]; u32 f1A8; s32 f1AC[4]; s32 f1BC; } Conn_1c0;
extern s32 net_clock_elapsed_ms(s32 *, u32 *);
extern u16 net_make_message_header(s32, s32);
extern s32 net_endpoint_broadcast(s32, s32, IovList *);
extern void net_clock_get(s32 *);
/* While flag +0x1BC is set, broadcasts a 2-byte message every 500 ms or more, at most 10 times. */
s32 net_session_send_keepalive(Conn_1c0 *session) {
    IovList spans;
    u32 elapsed[1];
    u16 message[1];
    if (session->f1BC != 0 && session->f1A8 < 10) {
        net_clock_elapsed_ms(session->f1AC, elapsed);
        if (elapsed[0] > 500) {
            message[0] = net_make_message_header(4, 2);
            spans.count = 0;
            spans.total = 0;
            spans.v[spans.count].p = message;
            spans.v[spans.count].n = sizeof(message);
            spans.total += sizeof(message);
            spans.count++;
            net_endpoint_broadcast(session->f0, 0, &spans);
            session->f1A8++;
            net_clock_get(session->f1AC);
        }
    }
    return 0;
}
