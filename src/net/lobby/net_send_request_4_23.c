/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_send_message(s32, s32, s32, void *);

/* Sends the 112-byte request of class 4, type 0x23 with no reply callback. Returns 0, -15, -16
   or -5. */
s32 net_send_request_4_23(u8 *request)
{
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x6F] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    return net_send_message(4, 0x23, 0x70, request) == 0 ? 0 : -5;
}
