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
extern s32 net_send_request_1_66(u8 *obj, s32 arg1, s32 arg2);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern int mp_clan_refresh(void *, int);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 mp_clan_request_header[];
extern u8 *mp_session;
extern u8 online_session_state_short[];
extern u8 net_forward_clan_answer_invite_reply[];

/* Accepts or declines a clan invitation (response 1 or 2, probably in that order) with a
   message, waits for the reply and then reloads the clan. Returns 0 on failure. */
s32 mp_clan_answer_invite(u8 *clan, s32 invite_id, s32 response, s32 message) {
    s32 request[64];
    s32 ok;
    u8 *menu = mp_session;
    u8 *d;
    void *name = *(void **)(menu + 0x64);

    *(u16 *)request = mp_clan_request_header[0];
    libc_strcpy((u8 *)request + 0x15, name);
    request[10] = invite_id;
    request[11] = response;
    text_to_utf8_n_mp((s32)request + 0x30, message, 0xC8);
    clan[0xB8] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_66((u8 *)request, (s32)net_forward_clan_answer_invite_reply, 0));
    d = online_session_state_short;
    ok = 1;
    while (clan[0xB8] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(d + 0x2C4) != 0) {
            *(s32 *)(menu + 0x10) = 0x1B;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x1B;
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
    clan[0xB8] = 0;
    if (ok != 0) {
        if (*(s32 *)(clan + 0xBC) != 0) {
            *(s32 *)(menu + 0x10) = 0x19;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x19;
            }
            ok = 0;
        }
        if (ok != 0) {
            ok = mp_clan_refresh(clan, 0);
        }
    }
    return ok;
}
