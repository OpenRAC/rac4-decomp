/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_msg_1_f0_callback_short;
extern s32 net_msg_1_f0_context_short;
extern s32 net_send_message(s32, s32, s32, void *);

/* Sends the 40-byte request of class 4, type 0x0F to the server and keeps callback and user_data
   for the reply. First writes zero at +0x14 to end a string in the request. A word of 100 or
   more in the request is reset to 0. Returns 0, -15 when the library is not ready, -16 without a
   server connection, or -5 when the send fails. */
s32 net_send_request_4_0f(u8 *request, s32 callback, s32 user_data)
{
    u32 tmp;

    request[0x14] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    tmp = *(u32 *)(request + 0x18);
    net_msg_1_f0_callback_short = callback;
    net_msg_1_f0_context_short = user_data;
    if (tmp >= 0x64) {
        *(s32 *)(request + 0x18) = 0;
    }
    return net_send_message(4, 0xF, 0x28, request) == 0 ? 0 : -5;
}
