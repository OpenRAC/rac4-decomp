#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u16 header;
    u8 pad2[0x16];
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    s32 f28;
    s32 f2C;
} MpChannelFilterRequest;

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_12(void *, void *, s32);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern void net_forward_channel_clear_filter_reply(void);
extern u16 default_message_header[];
extern s32 online_session_state_short[];
extern u8 *mp_session;

/* Runs a modal loop on the menu object until it finishes or a pad event aborts it. */
s32 mp_channel_clear_filter(u8 *arg0) {
    MpChannelFilterRequest sp;
    u8 *obj;
    s32 ret;

    sp.header = default_message_header[0];
    sp.f18 = 0xFFFFFFFFu;
    sp.f1C = 0xFFFFFFFFu;
    sp.f20 = 0xFFFFFFFFu;
    sp.f24 = 0xFFFFFFFFu;
    sp.f28 = 0;
    sp.f2C = 0x20;
    obj = mp_session;
    arg0[0xEC] = 1;
    obj[0] = 1;
    *(s32 *)(obj + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_4_12(&sp, net_forward_channel_clear_filter_reply, 0));
    ret = 1;
    while (arg0[0xEC] != 0) {
        if (net_get_last_result() != 0 || online_session_state_short[0xB1] != 0) {
            *(s32 *)(obj + 0x10) = 0x51;
            if (*(s32 *)(obj + 0x14) == 0) {
                *(s32 *)(obj + 0x14) = 0x51;
            }
            ret = 0;
            break;
        }
        obj[0x1C] = 1;
        net_run_wait_update_callback();
        obj[0x1C] = 0;
        if (net_request_check_timeout(obj, 1) == 0) {
            ret = 0;
            break;
        }
    }
    obj[0] = 0;
    arg0[0xEC] = 0;
    if (ret != 0 && *(s32 *)(arg0 + 0xF0) != 0) {
        *(s32 *)(obj + 0x10) = 0x51;
        if (*(s32 *)(obj + 0x14) == 0) {
            *(s32 *)(obj + 0x14) = 0x51;
        }
        ret = 0;
    }
    return ret;
}
