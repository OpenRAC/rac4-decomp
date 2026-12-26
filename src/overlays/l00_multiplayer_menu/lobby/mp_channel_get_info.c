#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_35(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(void *, s32);
extern void net_forward_channel_get_info_reply(void);
extern u16 default_message_header[];
extern u8 *mp_session;
extern u8 online_session_state_short[];

/* Requests the details of one channel and waits for the reply. Returns the cached channel
   record, or null on failure. */
void *mp_channel_get_info(u8 *channels, s32 world_id) {
    u8 request[0x30];
    u8 *lobby;
    u8 *net;
    u8 *record;
    void *p;
    s64 success;

    success = 1;
    lobby = mp_session;
    p = *(void **)(lobby + 0x64);
    *(u16 *)request = default_message_header[0];
    libc_strcpy(request + 0x15, p);
    *(s32 *)(request + 0x28) = world_id;
    channels[0xF4] = 1;
    lobby[0] = 1;
    *(s32 *)(lobby + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_35(request, (s32)net_forward_channel_get_info_reply, 0));
    net = online_session_state_short;
    while (channels[0xF4] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x54;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x54;
            }
            success = 0;
            break;
        }
        lobby[0x1C] = 1;
        net_run_wait_update_callback();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby[0] = 0;
    record = NULL;
    channels[0xF4] = 0;
    if (success != 0) {
        record = *(s32 *)(channels + 0x110) != 0 ? NULL : channels + 0xF8;
    }
    return record;
}
