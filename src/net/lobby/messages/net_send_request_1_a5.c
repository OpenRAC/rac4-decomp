/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_msg_1_a6_context;
extern s32 net_msg_1_a6_callback;
extern s32 net_send_message(s32, s32, s32, void *);

/* Sends the 472-byte request of class 1, type 0xA5 to the server and keeps callback and
   user_data for the reply. First writes zero at +0x1D4 to end a string in the request. Returns
   0, -15 when the library is not ready, -16 without a server connection, or -5 when the send
   fails. */
s32 net_send_request_1_a5(u8 *request, s32 callback, s32 user_data)
{
    request[0x1D4] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    net_msg_1_a6_callback = callback;
    net_msg_1_a6_context = user_data;
    return net_send_message(1, 0xA5, 0x1D8, request) == 0 ? 0 : -5;
}
