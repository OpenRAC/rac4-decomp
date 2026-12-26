/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_send_message(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 net_lobby_state[];
extern s32 net_lobby_connection[];

/* Clears the flag at offset 0x10, then calls `net_send_message` when both globals are set. */
s32 net_send_request_1_49(u8 *arg0) {
    if (net_lobby_state[0] != 1) {
        return -0xF;
    }
    if (net_lobby_connection[0] == 0) {
        return -0x10;
    }
    arg0[0x10] = 0;
    return (net_send_message(1, 0x49, 0x18, arg0) == 0) ? 0 : -5;
}
