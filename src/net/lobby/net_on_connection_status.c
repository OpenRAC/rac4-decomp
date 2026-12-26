/* cflags: @ee296 -O2 -G0 */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*Cb)(s32, s32);
typedef struct { s32 connection_id; s32 status; } ConnectionStatusMessage;
extern s32 net_lobby_connection;
extern s16 D_00169CD8;
extern void net_resend_request_4_12(void);
extern Cb net_get_connection_callback(void);
extern s32 net_get_connection_user_data(void);

/* Connection callback: stores the connection id from the message (calling `net_resend_request_4_12` first
   when the status is 1 and D_00169CD8 is 1), then passes the id and user data to the registered
   connection callback. */
void net_on_connection_status(ConnectionStatusMessage *message) {
    if (message->status == 1) {
        net_lobby_connection = message->connection_id;
        if (D_00169CD8 == 1) {
            net_resend_request_4_12();
        }
    } else {
        net_lobby_connection = message->connection_id;
    }
    if (net_get_connection_callback() != 0) {
        s32 a = net_get_connection_user_data();
        net_get_connection_callback()(net_lobby_connection, a);
    }
}
