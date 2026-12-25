/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_session_on_peer_lost(s32, s32, s32, s32);

/* Handler for link event 4: treats it as a lost peer (`net_session_on_peer_lost` with type 3). */
s32 net_session_on_link_lost_event_4(s32 session, s32 link, s32 reason) {
    return net_session_on_peer_lost(session, link, 3, reason);
}
