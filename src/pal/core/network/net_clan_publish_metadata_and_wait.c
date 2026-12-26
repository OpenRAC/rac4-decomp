#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 bytes[0x100];
} Block100;

typedef struct {
    u16 header;
    u8 pad2[0x13];
    s8 name[0x13];
    s32 f28;
    Block100 data;
} Packet;

typedef struct {
    u8 pad0[0x624];
    u8 clan_write_pending;
    u8 pad625[3];
    s32 clan_write_status;
} Profile;

extern Profile online_session_state_pal;
extern u16 net_stats_packet_header[];
extern s32 net_get_session_key(s8 *arg0);
extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 net_send_request_1_84(u8 *obj, s32 arg1, s32 arg2);
extern void net_on_clan_metadata_reply(u8 *o);
extern void net_set_last_result(s32);
extern s32 net_set_last_result_pal(void);
extern void net_set_wait_begin_callback(void);
extern void net_run_wait_update_callback(void);

// Sends a 0x12C-byte packet (header, name, arg0, a copy of the 0x100-byte block at arg1) with `net_on_clan_metadata_reply` as
// callback, then polls the +0x624 flag: 0 on a `net_set_last_result_pal` error, a 5000-tick timeout or a set +0x628 field, else 1.
s32 net_clan_publish_metadata_and_wait(s32 arg0, Block100 *arg1) {
    Packet pkt;
    s32 start;
    s32 ok;

    pkt.header = net_stats_packet_header[0];
    net_get_session_key(pkt.name);
    pkt.f28 = arg0;
    pkt.data = *arg1;
    online_session_state_pal.clan_write_pending = 1;
    start = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_84((u8 *)&pkt, (s32)net_on_clan_metadata_reply, 0));
    net_set_wait_begin_callback();
    ok = 1;
    while (online_session_state_pal.clan_write_pending != 0) {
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
    online_session_state_pal.clan_write_pending = 0;
    if (ok != 0 && online_session_state_pal.clan_write_status != 0) {
        ok = 0;
    }
    return ok;
}
