#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x2C4];
    s32 f2C4;
} OnlineSession;

extern u16 mp_game_list_message_header[];
extern s32 mp_session;
extern OnlineSession online_session_state_short;
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_33(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *obj, s32 arg1);
extern void net_forward_game_list_add_filter_reply();

/* Sends a game list filter and waits for the reply. On success stores the new filter's id
   through filter_id_out and returns 1; records error 0x40 or 0x50 on failure. */
s32 mp_game_list_add_filter(u8 *list, s32 field, s32 arg2, s32 arg3, s32 arg4, s32 *filter_id_out) {
    u8 request[0x28];
    u8 *lobby;
    s32 ok;
    s32 v;

    *(s32 *)(request + 0x18) = field;
    *(s32 *)(request + 0x20) = arg2;
    *(u16 *)request = mp_game_list_message_header[0];
    *(s32 *)(request + 0x24) = arg3;
    *(s32 *)(request + 0x1C) = arg4;
    lobby = (u8 *)mp_session;
    list[0] = 1;
    lobby[0] = 1;
    v = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    *(s32 *)(lobby + 8) = v;
    net_set_last_result(net_send_request_4_33(request, (s32)net_forward_game_list_add_filter_reply, 0));
    ok = 1;
    while (list[0] != 0) {
        if (net_get_last_result() != 0 || online_session_state_short.f2C4 != 0) {
            *(s32 *)(lobby + 0x10) = 0x40;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x40;
            }
            ok = 0;
            break;
        }
        lobby[0x1C] = 1;
        net_run_wait_update_callback();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            ok = 0;
            break;
        }
    }
    lobby[0] = 0;
    list[0] = 0;
    if (ok != 0) {
        if (*(s32 *)(list + 4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x50;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x50;
            }
            ok = 0;
        }
    }
    if (ok != 0) {
        *filter_id_out = *(s32 *)(list + 8);
    }
    return ok;
}
