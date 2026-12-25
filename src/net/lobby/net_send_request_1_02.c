/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_send_message(s32, s32, s32, s32);

/* Sends the 124-byte request of class 1, type 0x02 to the server; no reply callback is stored.
   First writes zero at +0x10, +0x57, +0x77 to end strings in the request. Returns 0, -15 when
   the library is not ready, -16 without a server connection, or -5 when the send fails. */
s32 net_send_request_1_02(u8 *request)
{
    request[0x10] = 0;
    request[0x57] = 0;
    request[0x77] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    return net_send_message(1, 2, 0x7C, (s32)request) == 0 ? 0 : -5;
}
