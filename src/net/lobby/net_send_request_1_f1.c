/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_msg_1_f2_context_full;
extern s32 net_msg_1_f2_callback_full;
extern s32 net_send_message(s32, s32, s32, s32);

typedef struct {
    u8 pad0[0x14];
    u8 name_terminator;
    u8 pad15[7];
    u32 f1C;
} LobbyRequest;

/* Sends the 36-byte request of class 1, type 0xF1 to the server and keeps callback and user_data
   for the reply. First writes zero at +0x14 to end a string in the request. A word of 100 or
   more in the request is reset to 0. Returns 0, -15 when the library is not ready, -16 without a
   server connection, or -5 when the send fails. */
s32 net_send_request_1_f1(LobbyRequest *request, s32 callback, s32 user_data)
{
    u32 count;

    request->name_terminator = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    count = request->f1C;
    net_msg_1_f2_callback_full = callback;
    net_msg_1_f2_context_full = user_data;
    if (count >= 100) {
        request->f1C = 0;
    }
    return net_send_message(1, 0xF1, 0x24, (s32)request) == 0 ? 0 : -5;
}
