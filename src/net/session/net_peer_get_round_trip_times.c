/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

s32 net_connection_get_round_trip_times(s32, s32);

/* Calls `net_connection_get_round_trip_times` with arg2 on peer arg1's first link, or its second when the first is
   unset. Returns its error, or 2 for a null session. */
s32 net_peer_get_round_trip_times(u8 *session, s32 peer_index, s32 arg2) {
    s32 i;
    s32 off;
    s32 result;
    u8 *peer;

    i = peer_index & 0xFFFF;
    off = ((i << 2) + i) << 4;
    if (session == 0) {
        return 2;
    }
    peer = (u8 *)(off + *(s32 *)(session + 0x184));
    if (*(s32 *)(peer + 4) != 0) {
        result = net_connection_get_round_trip_times(*(s32 *)(peer + 4), arg2);
        if (result != 0) {
            return result;
        }
    } else {
        if (*(s32 *)(peer + 8) != 0) {
            result = net_connection_get_round_trip_times(*(s32 *)(peer + 8), arg2);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}
