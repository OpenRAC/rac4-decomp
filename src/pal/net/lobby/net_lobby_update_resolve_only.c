/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern s32 dme_get_local_time(s32 *arg0);
extern s32 net_resolve_send_pending_request(void);
extern s32 net_lobby_state;

/* Polls `dme_get_local_time` and returns the result of `net_resolve_send_pending_request`, or -15 when the library is not
   ready. */
s32 net_lobby_update_resolve_only(void) {
    s32 local = 0;

    dme_get_local_time(&local);
    if (net_lobby_state == 1) {
        return net_resolve_send_pending_request();
    }
    return -0xF;
}
