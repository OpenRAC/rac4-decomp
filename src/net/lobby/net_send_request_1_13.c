/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 D_00169D50;
extern s32 net_msg_1_14_callback_full;
extern s32 net_msg_1_14_context_full;
extern s32 net_send_message(s32, s32, s32, s32);

/* Sends the 70-byte request of class 1, type 0x13 to the server and keeps callback and user_data
   for the reply. Returns -20 while D_00169D50 is 1. Returns 0, -15 when the library is not
   ready, -16 without a server connection, or -5 when the send fails. */
s32 net_send_request_1_13(u8 *request, s32 callback, s32 user_data)
{
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    if (D_00169D50 == 1) {
        return -20;
    }
    net_msg_1_14_callback_full = callback;
    net_msg_1_14_context_full = user_data;
    return net_send_message(1, 0x13, 0x46, (s32)request) == 0 ? 0 : -5;
}
