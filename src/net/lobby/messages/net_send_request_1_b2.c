/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_msg_1_b3_callback;
extern s32 net_msg_1_b3_context;
extern s32 net_send_message(s32, s32, s32, s32);

/* Sends the 176-byte request of class 1, type 0xB2 to the server and keeps callback and
   user_data for the reply. First writes zero at +0xAC to end a string in the request. Returns 0,
   -15 when the library is not ready, -16 without a server connection, or -5 when the send fails. */
s32 net_send_request_1_b2(u8 *request, s32 callback, s32 user_data)
{
    request[0xAC] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    net_msg_1_b3_callback = callback;
    net_msg_1_b3_context = user_data;
    return net_send_message(1, 0xB2, 0xB0, (s32)request) == 0 ? 0 : -5;
}
