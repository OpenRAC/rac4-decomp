/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 net_send_message(s32, s32, s32, void *);
extern s32 net_lobby_state;
extern s32 net_lobby_connection;

/* Sends the 80-byte request of class 4, type 0x0A to the server; no reply callback is stored.
   First writes zero at +0x14, +0x25 to end strings in the request. Returns 0, -15 when the
   library is not ready, -16 without a server connection, or -5 when the send fails. */
s32 net_send_request_4_0a(char *request) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (net_lobby_state != 1) return -0xF;
    if (net_lobby_connection == 0) return -0x10;
    return (net_send_message(4, 0xA, 0x50, request) == 0) ? 0 : -5;
}
