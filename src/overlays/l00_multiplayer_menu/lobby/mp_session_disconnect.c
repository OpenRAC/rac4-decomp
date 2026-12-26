#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void voice_timer_stop(void);
extern s32 net_lobby_init_disconnect_request(void *o);
extern s32 net_lobby_disconnect(void *, s32);
extern void mp_buddies_wait_request(void *);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern void mp_session_disconnect_done(void);
extern u8 online_session_state_short[];
extern u8 *mp_session;
extern u8 D_0021DF99;

/* Per-frame step of the menu object: runs the busy loop and returns 1 while the step stays active. */
s32 mp_session_disconnect(void *arg0)
{
    s32 sp[4];
    u8 *obj = arg0;
    u8 *owner = mp_session;
    s32 result;

    if (online_session_state_short[0x265] != 0) {
        voice_timer_stop();
        online_session_state_short[0x265] = 0;
    }
    if (D_0021DF99 != 0) {
        mp_buddies_wait_request(*(void **)(owner + 0x38));
    }
    net_lobby_init_disconnect_request(sp);
    sp[0] = *(s32 *)(online_session_state_short + 0xC);
    sp[2] = (s32)mp_session_disconnect_done;
    obj[0x175] = 1;
    owner[0] = 1;
    *(s32 *)(owner + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_lobby_disconnect(sp, 0));
    result = 1;
    for (;;) {
        u8 *t = online_session_state_short;
        if (obj[0x175] == 0) {
            break;
        }
        if (net_get_last_result() != 0 || *(s32 *)(t + 0x2C4) != 0) {
            *(s32 *)(owner + 0x10) = 0x5B;
            if (*(s32 *)(owner + 0x14) == 0) {
                *(s32 *)(owner + 0x14) = 0x5B;
            }
            result = 0;
            break;
        }
        owner[0x1C] = 1;
        net_run_wait_update_callback();
        owner[0x1C] = 0;
        if (net_request_check_timeout(owner, 0) == 0) {
            result = 0;
            break;
        }
    }
    owner[0] = 0;
    *(u8 *)(*(u8 **)(owner + 0x38) + 8) = 0;
    obj[0x175] = 0;
    online_session_state_short[0x2D5] = 0;
    obj[0x11E] = 0;
    return result;
}
