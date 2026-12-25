/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_map_transport_error(s32);
extern s32 net_session_api[];
extern s32 net_transport_api[];

/* Applies timeouts to a connection: peer-type connections use one peer interface call, others
   set the send and receive timeouts on the transport. Returns 0 or an error. */
s32 dme_apply_timeouts(u8 *connection, s32 send_timeout, s32 receive_timeout) {
    s32 status;
    if (*(s32 *)(connection + 0x468) == 2) {
        s32 (**vt)(s32) = *(s32 (***)(s32))net_transport_api;
        if (vt[0x28 / 4](*(s32 *)(connection + 0x474)) != 0) return 0x25;
    } else {
        s32 *p = net_session_api;
        s32 (**vt1)(s32) = *(s32 (***)(s32))p;
        s32 (**vt)(s32, s32);
        status = dme_map_transport_error(vt1[0x48 / 4](*(s32 *)(connection + 0x470)));
        if (status != 0) return status;
        vt = *(s32 (***)(s32, s32))p;
        status = dme_map_transport_error(vt[0x4C / 4](*(s32 *)(connection + 0x470), receive_timeout));
        if (status != 0) return status;
    }
    return 0;
}
