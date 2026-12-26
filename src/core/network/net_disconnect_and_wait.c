#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"
/* PAL donor: src/pal/core/network/net_disconnect_and_wait.c at 34af0c02. */

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void libc_memset(void *, s32, s32);
extern s32 dme_default_disconnect_options(void *arg0);
extern s32 dme_disconnect(s32 arg0);
extern s32 dme_update(void);
extern void net_run_wait_update_callback(void);
extern void net_on_disconnect_done(void);

extern s32 current_level;
/* Keep the retail gp-relative access. No src/ file defines this flag; `net_on_disconnect_done` sets it. */
u8 net_disconnect_wait_done __attribute__((weak)) = 0;

struct OnlineSessionState {
    s32 connection_stage;
    u8 p0[4];
    s32 connection;
    u8 p1[0x1675];
    u8 f1681;
};
extern struct OnlineSessionState online_session_state;

typedef struct {
    s32 connection;
    s32 f4;
    void (*callback)(void);
    s32 fC;
} Request;

/* Unless `current_level` is <= 0, in 0x29..0x50, 0x1A0A or 0x25EC, clears `online_session_state`.f8 and returns 0; else sends a request with callback `net_on_disconnect_done` and polls until it sets the flag: returns 1 with f0 = 8 on an error code or after 15000 time units. */
s32 net_disconnect_and_wait(void) {
    Request req;
    s32 v;
    s32 start;
    s32 r;

    v = current_level;
    if (v > 0 && (u32)(v - 0x29) >= 0x28 && v != 0x1A0A && v != 0x25EC) {
        online_session_state.connection = 0;
        return 0;
    }
    start = func_0012FEB0(timer_get_ticks(), 0x24000);
    libc_memset(&req, 0, 0x10);
    dme_default_disconnect_options(&req);
    req.callback = net_on_disconnect_done;
    req.connection = online_session_state.connection;
    req.f4 = 1;
    net_disconnect_wait_done = 0;
    dme_disconnect((s32)&req);
    while (net_disconnect_wait_done == 0) {
        net_run_wait_update_callback();
        r = dme_update();
        if (r != 12 && r != 0) {
            online_session_state.connection_stage = 8;
            online_session_state.connection = 0;
            return 1;
        }
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start > 15000) {
            online_session_state.connection_stage = 8;
            online_session_state.connection = 0;
            return 1;
        }
    }
    online_session_state.f1681 = 0;
    online_session_state.connection = 0;
    return 0;
}
