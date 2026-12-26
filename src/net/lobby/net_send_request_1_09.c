/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_reply_1_09_callback;
extern s32 net_reply_1_09_user_data;
extern s32 net_send_message(s32, s32, s32, s32);

/* Sends the 108-byte request of class 1, type 0x09 to the server and keeps callback and
   user_data for the reply. First writes zero at +0x14, +0x25, +0x4B, +0x6B to end strings in the
   request. Returns 0, -15 when the library is not ready, -16 without a server connection, or -5
   when the send fails. */
s32 net_send_request_1_09(u8 *request, s32 callback, s32 user_data)
{
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    request[0x6B] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    net_reply_1_09_callback = callback;
    net_reply_1_09_user_data = user_data;
    return net_send_message(1, 0x9, 0x6C, (s32)request) == 0 ? 0 : -5;
}
