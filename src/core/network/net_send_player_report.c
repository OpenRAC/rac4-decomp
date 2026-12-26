#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_game_get_world_id(void);
extern s32 net_get_session_key(s8 *arg0);
extern s32 net_send_request_1_01();
extern s8 online_session_state[];

typedef struct {
    s32 w[13];
} PlayerReport;

/* Builds a 0x118-byte request holding the local id and a 52-byte record and sends it, noting the
   send time. Returns 1 when the call succeeds, 0 otherwise. */
s32 net_send_player_report(s32 time, void *record) {
    s8 request[0x118];
    s32 local_id;
    s32 result;
    s32 ok;

    local_id = net_game_get_world_id();
    if (local_id < 0) {
        ok = 0;
    } else {
        online_session_state[0x480] = 0;
        *(s32 *)(online_session_state + 0x484) = time;
        libc_memset(request, 0, 0x118);
        net_get_session_key(request);
        *(s32 *)(request + 0x14) = local_id;
        *(PlayerReport *)(request + 0x18) = *(PlayerReport *)record;
        result = net_send_request_1_01(request);
        net_set_last_result(result);
        ok = net_get_last_result() == 0;
    }
    return ok;
}
