/* cflags: -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 x[100];
} Blk;

typedef struct {
    u16 kind;
    u8 pad2[0x16];
    s32 which;
    Blk blk;
} Msg;

typedef struct {
    u8 pad0[0x610];
    u8 ladder_write_pending;
    u8 pad611[3];
    s32 ladder_write_status;
} OnlineSessionState;

extern OnlineSessionState online_session_state_pal;
extern u16 net_stats_packet_header;
extern void net_on_ladder_write_reply(u8 *);
extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 net_send_request_4_0b(u8 *, s32, s32);
extern void net_set_last_result(s32);
extern s32 net_set_last_result_pal(void);
extern void net_set_wait_begin_callback(void);
extern void net_run_wait_update_callback(void);

/* Sends a message (`net_stats_packet_header` header, `which` at +0x18, the 0x190-byte block at +0x1C) with
   `net_on_ladder_write_reply` as callback, then polls until the +0x610 flag clears: 0 on a `net_set_last_result_pal`
   error, a 5000-tick timeout or a set +0x614 field, else 1. */
s32 net_ladder_write_stats_and_wait(s32 which, Blk *src)
{
    Msg msg;
    s32 start;
    s32 ok;

    msg.kind = net_stats_packet_header;
    msg.which = which;
    msg.blk = *src;
    online_session_state_pal.ladder_write_pending = 1;
    start = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_0b((u8 *)&msg, (s32)net_on_ladder_write_reply, 0));
    net_set_wait_begin_callback();
    ok = 1;
    while (online_session_state_pal.ladder_write_pending != 0) {
        if (net_set_last_result_pal() != 0) {
            ok = 0;
            break;
        }
        net_run_wait_update_callback();
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start >= 0x1389) {
            ok = 0;
            break;
        }
    }
    online_session_state_pal.ladder_write_pending = 0;
    if (ok != 0 && online_session_state_pal.ladder_write_status != 0) {
        ok = 0;
    }
    return ok;
}
