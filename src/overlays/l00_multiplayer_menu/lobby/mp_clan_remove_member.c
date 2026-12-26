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
extern s32 lobby_send_request_60();
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern int mp_clan_request_header[];
extern u8 *mp_session;
extern s32 online_session_state_short[];
extern char net_forward_clan_remove_member_reply[];

/* Removes a player from the clan and waits for the reply. Returns 0 on failure. */
s32 mp_clan_remove_member(u8 *clan, s32 player_id) {
    s32 request[12];
    s32 ok;
    u8 *menu = mp_session;
    void *name = *(void **)(menu + 0x64);
    s32 v;

    *(u16 *)request = *(u16 *)mp_clan_request_header;
    libc_strcpy((u8 *)request + 0x15, name);
    request[10] = player_id;
    request[11] = *(s32 *)clan;
    clan[0xC8] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(lobby_send_request_60(request, net_forward_clan_remove_member_reply, 0));
    ok = 1;
    while (clan[0xC8] != 0) {
        if (net_get_last_result() != 0 || online_session_state_short[0xB1] != 0) {
            *(s32 *)(menu + 0x10) = 0x1C;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x1C;
            }
            ok = 0;
            break;
        }
        menu[0x1C] = 1;
        net_run_wait_update_callback();
        menu[0x1C] = 0;
        if (net_request_check_timeout(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu[0] = 0;
    clan[0xC8] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0xCC);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x1C;
        } else {
            return ok;
        }
        *(s32 *)(menu + 0x10) = v;
        if (*(s32 *)(menu + 0x14) == 0) {
            *(s32 *)(menu + 0x14) = v;
        }
        ok = 0;
    }
    return ok;
}
