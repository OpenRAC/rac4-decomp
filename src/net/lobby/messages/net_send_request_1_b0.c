/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_msg_1_b1_callback;
extern s32 net_msg_1_b1_context;
extern s32 net_send_message(s32, s32, s32, s32);

/* Sends the 196-byte request of class 1, type 0xB0 to the server and keeps callback and
   user_data for the reply. First writes zero at +0xC0 to end a string in the request. Returns 0,
   -15 when the library is not ready, -16 without a server connection, or -5 when the send fails. */
s32 net_send_request_1_b0(u8 *request, s32 callback, s32 user_data)
{
    request[0xC0] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    net_msg_1_b1_callback = callback;
    net_msg_1_b1_context = user_data;
    return net_send_message(1, 0xB0, 0xC4, (s32)request) == 0 ? 0 : -5;
}
