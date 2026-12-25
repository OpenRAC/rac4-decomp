/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 D_001BC894;
extern s32 D_001BCA8C;
extern s32 net_send_message(s32, s32, s32, void *);

/* Sends the 44-byte request of class 1, type 0x35 to the server and keeps callback and user_data
   for the reply. First writes zero at +0x14, +0x25 to end strings in the request. Returns 0, -15
   when the library is not ready, -16 without a server connection, or -5 when the send fails. */
s32 net_send_request_1_35(u8 *request, s32 callback, s32 user_data)
{
    request[0x14] = 0;
    request[0x25] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    D_001BCA8C = callback;
    D_001BC894 = user_data;
    return net_send_message(1, 0x35, 0x2C, request) == 0 ? 0 : -5;
}
