/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char b[0xA4]; } Req;
extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_reply_4_14_user_data;
extern s32 net_reply_4_14_callback;
extern s32 net_send_message(s32, s32, s32, void *);
/* Sends the 164-byte request of class 4, type 0x14 to the server and keeps callback and
   user_data for the reply. First writes zero at +0x14, +0x25, +0x6F, +0x8F to end strings in the
   request. Returns 0, -15 when the library is not ready, -16 without a server connection, or -5
   when the send fails. */
s32 net_send_request_4_14(Req *request, s32 callback, s32 user_data) {
    request->b[0x14] = 0;
    request->b[0x25] = 0;
    request->b[0x6F] = 0;
    request->b[0x8F] = 0;
    if (net_lobby_state != 1) {
        return -0xF;
    }
    if (net_lobby_connection == 0) {
        return -0x10;
    }
    net_reply_4_14_callback = callback;
    net_reply_4_14_user_data = user_data;
    return net_send_message(4, 0x14, 0xA4, request) != 0 ? -5 : 0;
}
