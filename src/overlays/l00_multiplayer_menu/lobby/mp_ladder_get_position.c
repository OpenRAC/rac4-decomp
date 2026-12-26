#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u16 header;
    u8 pad2[0x16];
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0xC];
} MpLadderPositionRequest;

typedef struct {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 in_wait_update;
} Lobby;

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void net_forward_ladder_get_position_reply(void);
extern s32 net_send_request_1_f1(void *, void (*)(void), s32);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 mp_ladder_message_header[];
extern Lobby *mp_session;
extern u8 online_session_state_short[];

/* Asks for a ladder position described by three values and waits for the reply. Returns the
   result block at +0x38 of the ladder, or NULL on failure (error 0x66). */
u8 *mp_ladder_get_position(u8 *ladder, s32 arg1, s32 arg2, s32 arg3) {
    MpLadderPositionRequest request;
    Lobby *lobby;
    u8 *state;
    s32 ok;

    request.header = mp_ladder_message_header[0];
    request.f18 = arg1;
    request.f1C = arg2;
    request.f20 = arg3;
    lobby = mp_session;
    ladder[0x14] = 1;
    lobby->busy = 1;
    lobby->request_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_f1(&request, net_forward_ladder_get_position_reply, 0));
    state = online_session_state_short;
    ok = 1;
    while (ladder[0x14] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(state + 0x2C4) != 0) {
            lobby->error = 0x66;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x66;
            }
            ok = 0;
            break;
        }
        lobby->in_wait_update = 1;
        net_run_wait_update_callback();
        lobby->in_wait_update = 0;
        if (net_request_check_timeout((u8 *)lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    ladder[0x14] = 0;
    lobby->busy = 0;
    if (ok != 0 && *(s32 *)(ladder + 0x50) != 0) {
        ok = 0;
    }
    return ok ? ladder + 0x38 : NULL;
}
