/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void net_read_message_header(void *p, s32 *a, u16 *b);
extern s32 net_session_dispatch_message(s32 *p, s32 a1, s32 a2, void *a3, s32 a4, s32 a5);
extern void net_conn_disconnect();

/* Walks a received run of messages, each behind a 2-byte type and length header, and dispatches
   each to `net_session_dispatch_message` until the byte count runs out or a length is 0. */
void net_session_dispatch_bundle(s32 transport, s32 link, u8 *data, s32 size, s32 sender, s32 arg5, s32 *session)
{
    u16 length;
    s32 type;
    s32 mask;
    s32 remaining;
    u8 *cursor;

    cursor = data;
    remaining = size;
    if (*session == transport || (net_conn_disconnect(), *session == transport)) {
        mask = sender & 0xFFFF;
        do {
            net_read_message_header(cursor, &type, &length);
            net_session_dispatch_message(session, mask, type, cursor, length, arg5);
            remaining -= length;
            cursor += length;
            if (length == 0) {
                break;
            }
        } while (remaining != 0);
    }
}
