/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_send_message(s32, s32, s32, void *);

/* Clears two flags and runs the request when the network is ready. */
s32 net_send_request_4_16(u8 *obj)
{
    obj[0x14] = 0;
    obj[0x25] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    return net_send_message(4, 0x16, 0x1C0, obj) == 0 ? 0 : -5;
}
