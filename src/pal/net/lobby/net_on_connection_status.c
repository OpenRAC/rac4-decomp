/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"
typedef void (*Callback)(s32, s32);
extern s32 net_lobby_connection;
extern s16 D_00169D58;
extern s32 net_get_connection_callback(void);
extern s32 net_get_connection_user_data(void);
extern void net_resend_request_4_12(void);
/* Connection callback: stores the connection id from the message (calling `net_resend_request_4_12` first
   when the status is 1 and D_00169D58 is 1), then passes the id and user data to the registered
   connection callback. */
void net_on_connection_status(s32 *p) {
    if (p[1] == 1) {
        net_lobby_connection = p[0];
        if (D_00169D58 == 1)
            net_resend_request_4_12();
    } else {
        net_lobby_connection = p[0];
    }
    if (net_get_connection_callback()) {
        s32 data = net_get_connection_user_data();
        ((Callback)net_get_connection_callback())(net_lobby_connection, data);
    }
}
