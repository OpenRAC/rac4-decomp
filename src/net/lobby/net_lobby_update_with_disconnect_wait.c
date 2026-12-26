/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_lobby_received_field_flags;
extern s32 net_msg_1_c8_reply_awaited;
extern s32 net_transport_error;
extern s32 net_lobby_awaited_field_flags;
extern s32 dme_get_local_time(s32 *);
extern s32 net_resolve_send_pending_request(void);
extern s32 dme_update(void);
extern void dme_disconnect(void *);
extern void net_on_disconnect_set_done(void);

/* When the awaited reply has arrived, clear the wait state and send the follow-up request;
   report any error the poll returned. */
s32 net_lobby_update_with_disconnect_wait(void) {
    struct {
        s32 f0;
        s32 f4;
        void (*f8)(void);
        s32 *fC;
    } msg;
    s32 t = 0;
    s32 done;
    s32 r;
    s32 e;

    dme_get_local_time(&t);
    if (net_lobby_state != 1) {
        return -0xF;
    }
    r = net_resolve_send_pending_request();
    if (r != 0) {
        return r;
    }
    e = dme_update();
    if (net_msg_1_c8_reply_awaited == 1 && net_lobby_awaited_field_flags == net_lobby_received_field_flags) {
        net_msg_1_c8_reply_awaited = 0;
        net_lobby_awaited_field_flags = 0;
        net_lobby_received_field_flags = 0;
        msg.f0 = net_lobby_connection;
        msg.f4 = 1;
        msg.f8 = net_on_disconnect_set_done;
        msg.fC = &done;
        done = 0;
        dme_disconnect(&msg);
        net_lobby_connection = 0;
        if (e == 0) {
            return 0;
        }
        return -3;
    }
    if (e == 0) {
        return 0;
    }
    net_transport_error = e;
    return -0xA;
}
