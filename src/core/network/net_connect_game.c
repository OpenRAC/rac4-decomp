#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Front-end state machine: primes the state block `online_session_state` and polls the state helpers until it leaves state 9. */
extern char *libc_strncpy(char *arg0, char *arg1, s32 arg2);
extern void net_run_wait_begin_callback(void);
extern void net_run_wait_update_callback(void);
extern void net_setup_host_role();
extern s32 net_shutdown(void);
extern s32 dme_set_timeouts(s32 arg0, s32 arg1, s32 arg2);
extern s32 dme_default_join_options(void *arg0);
extern s32 dme_update(void);
extern s32 dme_configure_voice(s32 arg0, s32 arg1);
extern s32 dme_join(void *arg0, void *arg1);
extern void net_on_connect_done(void);
extern void net_on_client_event(void);
extern void net_on_host_changed(void);
extern u8 online_session_state[];
extern s32 current_level;
u8 net_time_request_pending = 0;

/* Resets the peer tracking fields and connects to the game session, running the wait callbacks
   while the state is 9 (connecting). Returns 0 on success, 1 on failure. */
s32 net_connect_game(void) {
    s32 params[20];
    u8 sp50[0x10];
    s32 *p;
    u8 *d;
    u8 *state;
    u8 *d3;
    s32 connect_mode;
    s32 var_v1;
    s32 status;
    s32 a1;
    s32 a2;

    if (*(s32 *)online_session_state >= 0xA) {
        return 0;
    }
    online_session_state[0x6C8] = 0;
    p = (s32 *)(online_session_state + 0x7CC);
    online_session_state[0x7F8] = 0;
    var_v1 = 9;
    do {
        *(s32 *)((u8 *)p - 0x12C) = 0;
        var_v1 -= 1;
        *p = 0;
        p++;
    } while (var_v1 >= 0);
    net_time_request_pending = 0;
    d = online_session_state;
    *(s32 *)(d + 0x7F4) = 0;
    connect_mode = *(s32 *)(d + 0x258);
    if (connect_mode == 1) {
        *(s32 *)online_session_state = 10;
        if (current_level == 0) {
            d[0x265] = connect_mode;
        }
        *(s32 *)(d + 0x10) = 0;
        net_setup_host_role();
        return 0;
    }
    dme_configure_voice(*(s32 *)(d + 8), 0);
    *(s32 *)online_session_state = 9;
    if (dme_default_join_options(params) != 0) {
        return 1;
    }
    params[1] = *(s32 *)(d + 8);
    libc_strncpy((char *)params + 8, d + 0xFE, 0xC);
    params[5] = 3;
    params[7] = 2;
    params[8] = (s32)net_on_connect_done;
    params[10] = (s32)net_on_client_event;
    params[12] = (s32)net_on_host_changed;
    params[6] = 0;
    if (dme_join(params, sp50) != 0) {
        return 1;
    }
    net_run_wait_begin_callback();
    do {
        net_run_wait_update_callback();
        status = dme_update();
        if (status != 0 && status != 0xC) {
            net_shutdown();
            return 1;
        }
        var_v1 = *(s32 *)online_session_state;
    } while (var_v1 == 9);
    state = online_session_state;
    if (var_v1 != 0xA) {
        return 1;
    }
    net_setup_host_role();
    if (state[0x262] != 0) {
        a1 = 0;
        a2 = 0;
    } else if (state[0x260] != 0) {
        a1 = 0x5A;
        a2 = 0x5A;
    } else {
        a1 = 0;
        a2 = 0x1E;
    }
    d3 = online_session_state;
    return dme_set_timeouts(*(s32 *)(d3 + 8), a1, a2) != 0;
}
