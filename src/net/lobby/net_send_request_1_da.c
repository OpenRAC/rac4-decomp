/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 net_send_message(s32 arg0, s32 arg1, s32 arg2, void *arg3);

extern s32 net_lobby_state[];
extern s32 net_lobby_connection[];
extern s32 net_msg_1_db_context_short[];
extern s32 net_msg_1_db_callback_short[];

/* Sends the 36-byte request of class 1, type 0xDA to the server and keeps callback and user_data
   for the reply. First writes zero at +0x14 to end a string in the request. A word of 100 or
   more in the request is reset to 0. Returns 0, -15 when the library is not ready, -16 without a
   server connection, or -5 when the send fails. */
s32 net_send_request_1_da(void *request, s32 callback, s32 user_data) {
    s32 v;

    *(unsigned char *)((char *)request + 0x14) = 0;
    if (net_lobby_state[0] != 1) {
        return -0xF;
    }
    if (net_lobby_connection[0] == 0) {
        return -0x10;
    }
    v = *(s32 *)((char *)request + 0x1C);
    net_msg_1_db_callback_short[0] = callback;
    net_msg_1_db_context_short[0] = user_data;
    if ((unsigned int)v >= 0x64U) {
        *(s32 *)((char *)request + 0x1C) = 0;
    }
    return net_send_message(1, 0xDA, 0x24, request) ? -5 : 0;
}
