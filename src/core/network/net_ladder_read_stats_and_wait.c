#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

struct OnlineSessionState {
    u8 pad0[0x618];
    u8 ladder_read_pending;
    s32 ladder_read_buffer;
    s32 ladder_read_status;
};

struct LadderReadRequest {
    u16 header;
    u8 pad2[0x16];
    s32 unk18;
    s32 unk1C;
};

extern struct OnlineSessionState online_session_state;
extern u16 net_stats_packet_header[];
extern u64 timer_get_ticks(void);
extern void net_run_wait_begin_callback(void);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_0d(void *, void *, s32);
extern void net_on_ladder_read_reply(void);

/* Sends a request for two values and waits up to 5 seconds for its reply. Returns 1 on success,
   0 on a send error, timeout or nonzero status. */
s32 net_ladder_read_stats_and_wait(s32 first, s32 second, s32 user_data) {
    struct LadderReadRequest request;
    s32 start_ms;
    s32 ok;

    request.unk18 = first;
    request.unk1C = second;
    request.header = net_stats_packet_header[0];
    online_session_state.ladder_read_pending = 1;
    start_ms = (s32)(timer_get_ticks() / 0x24000);
    online_session_state.ladder_read_buffer = user_data;
    net_set_last_result(net_send_request_4_0d(&request, net_on_ladder_read_reply, 0));
    net_run_wait_begin_callback();
    ok = 1;
    while (online_session_state.ladder_read_pending != 0) {
        if (net_get_last_result() != 0) {
            ok = 0;
            break;
        }
        net_run_wait_update_callback();
        if ((s32)(timer_get_ticks() / 0x24000) - start_ms > 5000) {
            ok = 0;
            break;
        }
    }
    online_session_state.ladder_read_pending = 0;
    if (ok != 0 && online_session_state.ladder_read_status != 0) {
        ok = 0;
    }
    return ok;
}
