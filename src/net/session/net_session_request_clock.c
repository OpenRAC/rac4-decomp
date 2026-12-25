/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad[0x50];
} Type1;

typedef struct {
    u8 pad0[0x184];
    Type1 *f184;
    u8 pad188[0x14];
    u16 f19C;
    u16 f19E;
    u16 f1A0;
    u16 f1A2;
    u16 f1A4;
} Type2;

typedef struct {
    void *f0;
    s32 f4;
} Type3;

typedef struct {
    Type3 f0[8];
    s32 f40;
    s32 f44;
} Type4;

extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 dme_write_le32(u8 *p, u32 v);
extern s32 func_01EABC68(u32 *out);
extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern s32 net_session_send_to_peer(void *state, void *peer, u16 key, void *spans);

/* Sends the host a clock request stamped with the local time. Does nothing while the local peer
   has no index; returns 0xD4E6 when the host index is out of range or is this peer. */
s32 net_session_request_clock(Type2 *session) {
    Type4 spans;
    u8 buf[6];
    u32 now;
    u8 *message = buf;
    u8 *p;

    if (session->f1A2 >= session->f19C) {
        return 0xD4E6;
    }
    if (session->f1A2 == session->f1A4) {
        return 0xD4E6;
    }
    if (session->f1A4 == 0xFFFE) {
        return 0;
    }
    p = message + 2;
    func_01EABC68(&now);
    dme_write_le32(p, now);
    dme_write_le16(message, net_make_message_header(0xF, 6));
    spans.f44 = 0;
    spans.f40 = 0;
    spans.f0[spans.f44].f0 = message;
    spans.f0[spans.f44].f4 = 6;
    spans.f40 += 6;
    spans.f44++;
    return net_session_send_to_peer(session, &session->f184[session->f1A2], 0xF000, &spans);
}
