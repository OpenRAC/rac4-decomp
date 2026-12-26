#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_da();
extern int mp_clan_request_header[];
extern char net_forward_clan_request_members_reply[];

// Start a request when the slot is active and its id is set; returns 0 if the id is -1.
s32 mp_clan_request_members(u8 *arg0) {
    s32 buf[9];
    s32 r = 1;
    if (arg0[0x3D0] != 0) {
        if (*(s32 *)arg0 == -1) {
            return 0;
        }
        buf[6] = *(s32 *)arg0;
        *(u16 *)buf = *(u16 *)mp_clan_request_header;
        arg0[0x3D8] = 1;
        buf[7] = 0;
        buf[8] = 0;
        *(s32 *)(arg0 + 0x3DC) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        net_set_last_result(net_send_request_1_da(buf, net_forward_clan_request_members_reply, 0));
        if (net_get_last_result() != 0) {
            r = 0;
        }
    }
    return r;
}
