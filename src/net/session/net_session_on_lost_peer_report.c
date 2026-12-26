/* cflags: @ee296 -Os -G0 -fno-strict-aliasing -falign-jumps=8 */
#include "common.h"
#include "names/net.h"

extern s32 net_session_on_peer_lost(s32, s32, s32, s32);

typedef struct Pkt { u8 b0; u8 b1; u8 reporter_index; u8 b3; s8 c; s8 d; } Pkt;

/* Host only: a peer reports that it lost another one. When the reporter is still linked, the
   host drops its own link to the lost peer. */
s32 net_session_on_lost_peer_report(u8 *session, s32 a1, Pkt *message) {
    Pkt p;
    s32 peers;
    u8 *reporter;
    u8 *lost;
    u32 reporter_index;
    u32 lost_index;

    if (*(u16 *)(session + 0x1A4) != *(u16 *)(session + 0x1A2)) {
        return 0;
    }
    p = *message;
    peers = *(s32 *)(session + 0x184);
    reporter_index = *(u16 *)(&p.reporter_index);
    reporter = (u8 *)((((reporter_index << 2) + reporter_index) << 4) + peers);
    if (*(s32 *)(reporter + 4) == 0 && *(s32 *)(reporter + 8) == 0) {
        return 0;
    }
    lost_index = *(u16 *)(&p.c);
    lost = (u8 *)((((lost_index << 2) + lost_index) << 4) + peers);
    if (*(s32 *)(lost + 4) != 0) {
        net_session_on_peer_lost((s32)session, *(s32 *)(lost + 4), 1, 0xD2F3);
        return 0;
    }
    if (*(s32 *)(lost + 8) != 0) {
        net_session_on_peer_lost((s32)session, *(s32 *)(lost + 8), 1, 0xD2F3);
    }
    return 0;
}
