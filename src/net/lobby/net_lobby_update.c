/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_transport_error;
extern s32 D_00169D50;
extern s32 dme_get_local_time(s32 *);
extern s32 net_resolve_send_pending_request(void);
extern void net_billing_poll(void);
extern s32 dme_update(void);
/* Polls the transport and returns 0, -15 when the library is not ready, the error of
   `net_resolve_send_pending_request`, or -10 when `dme_update` fails (its error is kept). */
s32 net_lobby_update(void) {
    s32 t = 0;
    s32 error;
    dme_get_local_time(&t);
    if (net_lobby_state != 1) {
        return -0xF;
    }
    error = net_resolve_send_pending_request();
    if (error != 0) {
        return error;
    }
    if (D_00169D50 == 1) {
        net_billing_poll();
    }
    error = dme_update();
    if (error == 0) {
        return 0;
    }
    net_transport_error = error;
    return -0xA;
}
