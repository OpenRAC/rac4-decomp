/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0017FDC8. */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_send_message(s32, s32, s32, s32);
typedef void (*LobbyCallback)(void *, void *);
extern void *D_001BC830[124];
extern LobbyCallback D_001BCA28[124];
extern s32 D_0021D994;
extern s32 D_0021D998;

/* Store the callback and context for slot 104 and submit the lobby request. */
s32 func_01EDB108(u8 *request, LobbyCallback callback, void *context) {
    request[0xC8] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (!net_lobby_connection) {
        return -16;
    }
    D_0021D994 = *(s32 *)(request + 0xAC);
    D_001BCA28[104] = callback;
    D_001BC830[104] = context;
    D_0021D998 = *(s32 *)(request + 0xB0);
    return net_send_message(1, 0xA7, 0xCC, (s32)request) ? -5 : 0;
}
