/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    void *p;
    s32 n;
} Iov;

typedef struct {
    Iov v[8];
    s32 total;
    s32 count;
} IovList;

extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern s32 net_session_send_to_peers(void *c, void **arg1, u32 n, u16 d, s32 e5);

/* Records value at 0x1B8 of session and sends a 4-byte type-2 message carrying it; 2 if session is null. */
s32 net_session_set_local_value(u8 *session, s32 value) {
    IovList spans;
    struct { u16 f0; u8 f2; u8 f3; } msg;
    s32 result;

    msg.f0 = net_make_message_header(2, 4);
    msg.f2 = value;
    if (session == 0) {
        return 2;
    }
    *(s32 *)(session + 0x1B8) = value;
    spans.count = 0;
    spans.total = 0;
    spans.v[spans.count].p = &msg;
    spans.v[spans.count].n = 4;
    spans.total += 4;
    spans.count++;
    result = net_session_send_to_peers(session, 0, 0, 0xF000, (s32)&spans);
    if (result != 0 && result != 0xD2F3) {
        return result;
    }
    return 0;
}
