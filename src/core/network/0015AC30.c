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

struct S {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    u8 padC[0x218 - 0xC];
    s32 f218;
    s32 f21C;
    u8 pad220[0x2D8 - 0x220];
    s32 f2D8;
    u8 pad2DC[0x7F4 - 0x2DC];
    s32 f7F4;
};
extern struct S online_session_state;

/* How long ago the last value came; 0 when none has come yet. */
static __inline__ s32 since(struct S *p, s32 now) {
    if (p->f2D8 == 0) {
        return 0;
    }
    return now - p->f2D8;
}

/* Keeps the game clock in step with the server's: records when the last value came and takes a new one when it has moved. */
void func_0015AC30(void) {
    s32 v;
    s32 time;
    s32 now;
    s32 elapsed;
    struct S *sync;

    v = current_level;
    if (v > 0 && (u32)(v - 0x29) >= 0x28 && v != 0x1A0A && v != 0x25EC) {
        online_session_state.f2D8 = func_0012FEB0(timer_get_ticks(), 0x24000);
        return;
    }
    if (online_session_state.f8 == 0) {
        dme_get_local_time(&time);
    } else {
        dme_get_time(online_session_state.f8, &time);
    }
    now = func_0012FEB0(timer_get_ticks(), 0x24000);
    elapsed = since(&online_session_state, now);
    sync = &online_session_state;
    if (online_session_state.f0 >= 10) {
        if (time < sync->f21C || elapsed + 100 < time - sync->f21C) {
            sync->f7F4 = time;
        } else if (__builtin_abs(time - sync->f21C - elapsed) > 10) {
            online_session_state.f7F4 = time;
        }
    }
    online_session_state.f2D8 = now;
    online_session_state.f218 = time;
}
