#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_d6(u8 *obj, s32 arg1, s32 arg2);
extern u16 mp_buddies_message_header[];
extern u8 *mp_session;
extern u8 net_forward_buddies_request_reply[];

/* Requests the buddy list from the server when the buddy service is enabled and no request is
   pending, stamping the start time. Returns 0 only if sending failed. */
s32 mp_buddies_request(u8 *buddies) {
    s32 request[8];
    s32 result;
    u8 *o;
    result = 1;
    o = *(u8 **)(mp_session + 0x64);
    if (*buddies != 0 && buddies[8] == 0 && o[0x11E] != 0) {
        *(u16 *)request = mp_buddies_message_header[0];
        buddies[8] = 1;
        *(s32 *)(buddies + 0xC) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_1_d6((u8 *)request, (s32)net_forward_buddies_request_reply, 0));
        if (net_get_last_result() != 0) result = 0;
    }
    return result;
}
