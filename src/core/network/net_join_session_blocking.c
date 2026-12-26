#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strncpy(char *, char *, s32);
extern s32 kernel_delay_thread(s32 microseconds);
extern void net_setup_host_role();
extern s32 net_shutdown(void);
extern s32 dme_set_timeouts(s32 arg0, s32 arg1, s32 arg2);
extern s32 dme_default_join_options(void *arg0);
extern s32 dme_update(void);
extern s32 dme_configure_voice(s32 arg0, s32 arg1);
extern s32 dme_join(s32 arg0, s32 arg1);
extern void net_on_connect_done(void);
extern void net_on_client_event(void);
extern void net_on_host_changed(void);
extern u8 online_session_state[];
s8 net_time_request_pending = 0;

/* Resets the peer tracking fields and connects to the game session, sleeping while the state is
   9 (connecting). Returns 0 on success or when nothing needs doing, 1 on failure. */
s32 net_join_session_blocking(void) {
    s32 params[24];
    s32 i;
    s32 mode;
    s32 status;
    s32 first_value;
    s32 second_value;
    s32 *p;
    s32 *q;

    net_time_request_pending = 0;
    online_session_state[0x7F8] = 0;
    online_session_state[0x6C8] = 0;
    *(s32 *)(online_session_state + 0x7F4) = 0;
    for (i = 0; i < 10; i++) {
        p = (s32 *)(online_session_state + 0x7CC) + i;
        q = (s32 *)(online_session_state + 0x6A0) + i;
        *q = 0;
        *p = 0;
    }
    if (*(s32 *)online_session_state >= 0xA) {
        return 0;
    }
    mode = *(s32 *)(online_session_state + 0x258);
    if (mode == 1) {
        online_session_state[0x265] = mode;
        *(s32 *)online_session_state = 0xA;
        *(s32 *)(online_session_state + 0x10) = 0;
        net_setup_host_role();
        return 0;
    }
    dme_default_join_options(params);
    params[1] = *(s32 *)(online_session_state + 8);
    params[5] = 5;
    params[7] = 2;
    params[8] = (s32)net_on_connect_done;
    params[10] = (s32)net_on_client_event;
    params[12] = (s32)net_on_host_changed;
    params[6] = 0;
    libc_strncpy((char *)(params + 2), (char *)(online_session_state + 0xFE), 0xC);
    if (dme_join((s32)params, (s32)(params + 0x14)) != 0) {
        return 1;
    }
    *(s32 *)online_session_state = 9;
    do {
        kernel_delay_thread(0x1F4);
        status = dme_update();
        if (status != 0 && status != 0xC) {
            net_shutdown();
            return 1;
        }
    } while (*(s32 *)online_session_state == 9);
    if (*(s32 *)online_session_state != 0xA) {
        return 1;
    }
    net_setup_host_role();
    first_value = 0x5A;
    if (online_session_state[0x262]) {
        first_value = 0;
    }
    second_value = 0x5A;
    if (online_session_state[0x262]) {
        second_value = 0;
    }
    if (dme_set_timeouts(*(s32 *)(online_session_state + 8), first_value, second_value) != 0) {
        return 1;
    }
    dme_configure_voice(*(s32 *)(online_session_state + 8), 0);
    return 0;
}
