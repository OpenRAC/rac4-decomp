#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

struct OnlineSessionState {
    u8 pad0[0x2D5];
    u8 unk2D5;
    u8 pad2D6[0x1B2];
    u8 game_report_requested;
    s32 last_game_report_time;
};
extern struct OnlineSessionState online_session_state;
extern s32 match_setup;
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);
extern void net_game_report_refresh(void);
extern s32 net_is_game_creator(void);
extern s32 net_send_request_4_30(void *);

// When `net_is_game_creator` succeeds and the +0x2D5 flag of `online_session_state` is set: store
// value at +0x48C, clear +0x488, run `net_game_report_refresh` and `net_set_last_result` on the
// `net_send_request_4_30` result for the +0x490 block, and return whether `net_get_last_result`
// gave zero. Otherwise 0. The counter loop at the top has no effect.
s32 net_send_game_report(s32 value) {
    s32 result;
    s32 counter;
    if (match_setup != 0) {
        counter = 9;
        do {
            counter -= 1;
        } while (counter >= 0);
    }
    result = 0;
    if (net_is_game_creator() != 0) {
        if (online_session_state.unk2D5 != 0) {
            online_session_state.last_game_report_time = value;
            online_session_state.game_report_requested = 0;
            net_game_report_refresh();
            net_set_last_result(net_send_request_4_30((u8 *)&online_session_state + 0x490));
            result = net_get_last_result() == 0;
        }
    }
    return result;
}
