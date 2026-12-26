/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct MpLobby MpLobby;
struct MpLobby {
    char _p0[0x10];
    s32 error;
    s32 first_error;
    s32 f18;
};

s32 net_set_last_result(s32);

/* Clears the lobby's three error fields and the network library's last result. */
void mp_lobby_clear_errors(MpLobby *lobby) {
    lobby->error = 0;
    lobby->first_error = 0;
    lobby->f18 = 0;
    net_set_last_result(0);
}
