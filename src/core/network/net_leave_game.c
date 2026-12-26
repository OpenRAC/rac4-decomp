#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 online_session_state[];
extern s32 net_disconnect_and_wait(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void net_game_report_refresh(void);
extern void net_reset_report_timers(void);
extern u8 net_retained_client_is_set(void);
extern void net_player_records_reset(void);
extern s32 net_game_get_world_id(void);
extern u8 net_is_game_creator(void);
extern void voice_timer_stop(void);
extern s32 dme_leave(s32 arg0);
extern s32 net_get_session_key(s8 *arg0);
extern s32 net_send_request_4_30(void *);
extern s32 net_send_request_1_02(void *);

/* Reset-step of the `online_session_state` state machine: runs the setup calls, then moves state 0xA to 5. */
void net_leave_game(void) {
    s8 buf[0x80];

    if (net_is_game_creator() != 0) {
        if (online_session_state[0x2D5] != 0) {
            net_game_report_refresh();
            *(s32 *)(online_session_state + 0x60C) = 3;
            net_set_last_result(net_send_request_4_30(online_session_state + 0x490));
            net_get_last_result();
            *(s32 *)(buf + 0x78) = 0;
            buf[0x58] = 0;
            buf[0x18] = 0;
            net_get_session_key(buf);
            *(s32 *)(buf + 0x14) = net_game_get_world_id();
            net_set_last_result(net_send_request_1_02(buf));
            net_get_last_result();
        }
    }
    online_session_state[0x265] = 0;
    voice_timer_stop();
    if (*(s32 *)online_session_state == 0xA) {
        dme_leave(*(s32 *)(online_session_state + 8));
        *(s32 *)online_session_state = 7;
        net_disconnect_and_wait();
        online_session_state[0x250] = 0;
        *(s32 *)online_session_state = 5;
        online_session_state[0x251] = 0;
        if (net_retained_client_is_set() == 0) {
            *(s32 *)(online_session_state + 0x10) = -1;
        }
        *(s32 *)(online_session_state + 4) = 1;
        *(s32 *)(online_session_state + 8) = 0;
        *(s32 *)(online_session_state + 0x1C) = 0;
        *(s32 *)(online_session_state + 0x20) = 0;
        *(s32 *)(online_session_state + 0x3C) = 0;
        if (net_retained_client_is_set() == 0) {
            net_player_records_reset();
        }
        net_reset_report_timers();
    }
}
