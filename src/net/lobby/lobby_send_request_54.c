/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_msg_1_55_context_full;
extern s32 net_msg_1_55_callback_full;
extern s32 net_send_message(s32, s32, s32, void *);

/* Sends lobby request 0x54 (0x4C bytes) from `request` and stores the callback and its argument.
   Returns 0, -15 when not connected, -16 without a connection, or -5 if sending fails. */
s32 lobby_send_request_54(u8 *request, s32 callback, s32 user_data)
{
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    net_msg_1_55_callback_full = callback;
    net_msg_1_55_context_full = user_data;
    return net_send_message(1, 0x54, 0x4C, request) == 0 ? 0 : -5;
}
