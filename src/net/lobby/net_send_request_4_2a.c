/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_msg_4_2b_callback;
extern s32 net_msg_4_2b_context;
extern s32 net_send_message(s32, s32, s32, s32);

/* Sends the 21-byte request of class 4, type 0x2A to the server and keeps callback and user_data
   for the reply. Returns 0, -15 when the library is not ready, -16 without a server connection,
   or -5 when the send fails. */
s32 net_send_request_4_2a(u8 *request, s32 callback, s32 user_data)
{
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    net_msg_4_2b_callback = callback;
    net_msg_4_2b_context = user_data;
    return net_send_message(4, 0x2A, 0x15, (s32)request) == 0 ? 0 : -5;
}
