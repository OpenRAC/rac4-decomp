/* cflags: */
/* Same code as `mp_buddies_wait_request` (catalogue fingerprint), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    u8 pending;
    u8 pad9[3];
    s32 request_time;
} MpIgnoreWaitList;

typedef struct {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 in_wait_update;
} MpIgnoreWaitLobby;

typedef struct {
    u8 pad0[0x2C4];
    s32 f2C4;
} Type3;

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern s32 net_get_last_result(void);
extern MpIgnoreWaitLobby *mp_session;
extern Type3 online_session_state_short[];

/* Pumps a pending request until it clears or times out and reports success. */
s32 mp_ignore_wait_request(MpIgnoreWaitList *arg0)
{
    s32 result = 1;
    MpIgnoreWaitLobby *state = mp_session;

    if (arg0->pending != 0) {
        Type3 *status = online_session_state_short;

        do {
            if (net_get_last_result() != 0 || status->f2C4 != 0) {
                state->error = 1;
                if (state->first_error == 0) {
                    state->first_error = 1;
                }
                result = 0;
            }
            state->in_wait_update = 1;
            net_run_wait_update_callback();
            state->in_wait_update = 0;
            if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - arg0->request_time >= 0x3A99) {
                result = 0;
                break;
            }
        } while (arg0->pending != 0);
    }
    arg0->pending = 0;
    return result;
}
