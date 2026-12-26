#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern void net_set_last_result(s32 val);
extern s32 net_get_session_key(s8 *arg0);

typedef struct {
    s32 f0, f4, f8, fC;
    s32 error;
    s32 first_error;
} MpSessionKeyLobby;

MpSessionKeyLobby *mp_session = 0;

/* Passes arg0 to `net_get_session_key` and records menu error 0x57 if that returns nonzero. Returns 1 on
   success. */
s32 mp_session_fetch_key(s8 *arg0) {
    MpSessionKeyLobby *lobby = mp_session;
    s32 result = net_get_session_key(arg0);
    net_set_last_result(result);
    if (result != 0) {
        lobby->error = 0x57;
        if (lobby->first_error == 0) {
            lobby->first_error = 0x57;
        }
        return 0;
    }
    return 1;
}
