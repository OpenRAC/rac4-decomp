/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 state; s32 first_link; s32 second_link; s32 first_link_up; s32 second_link_up; } Item_14;
typedef struct { s32 state; s32 first_link; s32 second_link; s32 first_link_up; s32 second_link_up; u8 pad14[0x50 - 0x14]; } Item_50;
typedef struct { s32 endpoint; u8 pad4[0x184 - 4]; Item_50 *peers; u8 pad188[0x194 - 0x188]; s32 *target_links; u8 pad198[0x19C - 0x198]; u16 peer_capacity; } Ctx_19C;
extern s32 net_conn_send_to_many(s32, s32 *, u32, s32, s32);
/* Sends the spans to the count peers listed in peers, or to every connected peer (states 3 and 4)
   when peers is null. Returns 0xD2F3 when there is nobody to send to. */
s32 net_session_send_to_peers(Ctx_19C *session, Item_14 **peers, u32 count, u16 send_flags, s32 spans) {
    Item_50 *peer;
    u32 i;
    s32 result;
    if (peers != NULL) {
        for (i = 0; i < count; i++) {
            Item_14 *target = peers[i];
            if (target->first_link != 0 && target->first_link_up != 0) {
                session->target_links[i] = target->first_link;
            } else if (peers[i]->second_link != 0 && peers[i]->second_link_up != 0) {
                session->target_links[i] = peers[i]->second_link;
            } else {
                session->target_links[i] = 0;
            }
        }
    } else {
        count = 0;
        peer = session->peers;
        for (i = 0; i < session->peer_capacity; i++) {
            if ((u32)(peer->state - 3) < 2U) {
                if (peer->first_link != 0 && peer->first_link_up != 0) {
                    session->target_links[count++] = peer->first_link;
                } else if (peer->second_link != 0 && peer->second_link_up != 0) {
                    session->target_links[count++] = peer->second_link;
                }
            }
            peer++;
        }
    }
    if (count != 0) {
        result = net_conn_send_to_many(session->endpoint, session->target_links, count, send_flags, spans);
    } else {
        result = 0xD2F3;
    }
    return result;
}
