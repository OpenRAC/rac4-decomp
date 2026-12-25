/* cflags: @ee296 -O2 -G0 */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*Cb)(s32, s32);
typedef struct { s32 f0; s32 f4; } Msg;
extern s32 net_lobby_connection;
extern s16 D_00169CD8;
extern void func_01ED8338(void);
extern Cb net_get_connection_callback(void);
extern s32 net_get_connection_user_data(void);

/* Connection callback: stores the connection id from the message (calling func_01ED8338 first
   when the status is 1 and D_00169CD8 is 1), then passes the id and user data to the registered
   connection callback. */
void net_on_connection_status(Msg *message) {
    if (message->f4 == 1) {
        net_lobby_connection = message->f0;
        if (D_00169CD8 == 1) {
            func_01ED8338();
        }
    } else {
        net_lobby_connection = message->f0;
    }
    if (net_get_connection_callback() != 0) {
        s32 a = net_get_connection_user_data();
        net_get_connection_callback()(net_lobby_connection, a);
    }
}
