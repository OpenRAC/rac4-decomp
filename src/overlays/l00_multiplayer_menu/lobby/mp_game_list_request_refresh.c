#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_37(u8 *obj, s32 arg1, s32 arg2);
extern void net_forward_game_list_refresh_reply(void);
extern u16 mp_game_list_message_header[];

/* start the timer for the object and report whether the follow-up query is zero */
s32 mp_game_list_request_refresh(u8 *arg0) {
    u8 buf[0x20];
    s32 r;

    *(u16 *)buf = mp_game_list_message_header[0];
    *(u16 *)(buf + 0x18) = *(u16 *)(arg0 + 0x2C);
    *(u16 *)(buf + 0x16) = 1;
    arg0[0x20] = 1;
    *(s32 *)(arg0 + 0x24) = func_0012FEB0(timer_get_ticks(), 0x24000);
    r = net_send_request_4_37(buf, (s32)net_forward_game_list_refresh_reply, 0);
    net_set_last_result(r);
    return net_get_last_result() == 0;
}
