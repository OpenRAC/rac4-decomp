/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_session_on_peer_lost(s32, s32, s32, s32);

typedef struct __attribute__((packed)) {
    u16 a;
    u16 id;
    s8 b4;
    s8 b5;
} Pkt;

/* Drops the link to the peer named by the message, when its join number still matches. */
s32 net_session_on_peer_removed(u8 *session, s32 unused, Pkt *message) {
    Pkt pkt = *message;
    u16 join_number;
    u8 *peer;
    s32 link;
    s32 result;

    join_number = *(u16 *)&pkt.b4;
    peer = (u8 *)(pkt.id * 0x50 + *(s32 *)(session + 0x184));
    if (*(u16 *)(peer + 0x34) != join_number) {
        return 0;
    }
    result = 0;
    link = *(s32 *)(peer + 4);
    if (link != 0) {
        net_session_on_peer_lost((s32)session, link, 1, 0xD2F3);
        return result;
    }
    link = *(s32 *)(peer + 8);
    if (link != 0) {
        net_session_on_peer_lost((s32)session, link, 1, 0xD2F3);
    }
    return result;
}
