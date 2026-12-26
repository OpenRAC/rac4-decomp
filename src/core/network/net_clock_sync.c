#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void dme_get_local_time(s32 *);
extern void dme_get_time(s32, s32 *);

extern s32 current_level;

struct OnlineSessionState {
    s32 connection_stage;
    u8 pad4[4];
    s32 connection;
    u8 padC[0x218 - 0xC];
    s32 server_time;
    s32 last_server_time;
    u8 pad220[0x2D8 - 0x220];
    s32 last_sync_time;
    u8 pad2DC[0x7F4 - 0x2DC];
    s32 last_clock_change_time;
};
extern struct OnlineSessionState online_session_state;

/* How long ago the last value came; 0 when none has come yet. */
static __inline__ s32 since(struct OnlineSessionState *p, s32 now) {
    if (p->last_sync_time == 0) {
        return 0;
    }
    return now - p->last_sync_time;
}

/* Keeps the game clock in step with the server's: records when the last value came and takes a new one when it has moved. */
void net_clock_sync(void) {
    s32 v;
    s32 time;
    s32 now;
    s32 elapsed;
    struct OnlineSessionState *sync;

    v = current_level;
    if (v > 0 && (u32)(v - 0x29) >= 0x28 && v != 0x1A0A && v != 0x25EC) {
        online_session_state.last_sync_time = func_0012FEB0(timer_get_ticks(), 0x24000);
        return;
    }
    if (online_session_state.connection == 0) {
        dme_get_local_time(&time);
    } else {
        dme_get_time(online_session_state.connection, &time);
    }
    now = func_0012FEB0(timer_get_ticks(), 0x24000);
    elapsed = since(&online_session_state, now);
    sync = &online_session_state;
    if (online_session_state.connection_stage >= 10) {
        if (time < sync->last_server_time || elapsed + 100 < time - sync->last_server_time) {
            sync->last_clock_change_time = time;
        } else if (__builtin_abs(time - sync->last_server_time - elapsed) > 10) {
            online_session_state.last_clock_change_time = time;
        }
    }
    online_session_state.last_sync_time = now;
    online_session_state.server_time = time;
}
