/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_msg_4_0e_context_short;
extern s32 net_msg_4_0e_callback_short;
extern s32 net_send_message(s32, s32, s32, void *);

/* Clear the state byte and start the 4/0xD/0x20 job once the two flags allow
   it; -15, -16 and -5 are the refusal codes. */
s32 net_send_request_4_0d(u8 *obj, s32 arg1, s32 arg2)
{
    obj[0x14] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    net_msg_4_0e_callback_short = arg1;
    net_msg_4_0e_context_short = arg2;
    return net_send_message(4, 0xD, 0x20, obj) == 0 ? 0 : -5;
}
