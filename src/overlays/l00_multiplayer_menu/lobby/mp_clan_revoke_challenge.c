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
extern s32 net_send_request_1_76(u8 *obj, s32 arg1, s32 arg2);
extern s32 mp_clan_request_challenges(void *, u8, s32);
extern s32 net_request_check_timeout(void *, s32);
extern void net_forward_clan_revoke_challenge_reply(void);
extern void *mp_session;
extern u16 mp_clan_request_header[];
extern u8 online_session_state_short[];

/* Withdraws a clan challenge, waits for the reply and requests the challenge list again. Returns
   0 on failure. */
s32 mp_clan_revoke_challenge(u8 *clan, s32 challenge_id) {
    u8 request[0x30];
    void *menu;
    void *temp_a1;
    u16 temp_u16;
    u8 *temp_s0;
    s32 ok;
    s32 temp_v1;
    s32 var_v1;

    menu = mp_session;
    temp_u16 = mp_clan_request_header[0];
    temp_a1 = *(void **)((u8 *)menu + 0x64);
    *(u16 *)request = temp_u16;
    libc_strcpy(request + 0x15, temp_a1);
    *(s32 *)(request + 0x28) = challenge_id;
    clan[0xA0] = 1;
    *(u8 *)menu = 1;
    *(s32 *)((u8 *)menu + 0x8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_76(request, (s32)&net_forward_clan_revoke_challenge_reply, 0));
    ok = 1;
    temp_s0 = online_session_state_short;
    while (clan[0xA0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(temp_s0 + 0x2C4) != 0) {
            *(s32 *)((u8 *)menu + 0x10) = 0x22;
            if (*(s32 *)((u8 *)menu + 0x14) == 0) {
                *(s32 *)((u8 *)menu + 0x14) = 0x22;
            }
            ok = 0;
            break;
        }
        *(u8 *)((u8 *)menu + 0x1C) = 1;
        net_run_wait_update_callback();
        *(u8 *)((u8 *)menu + 0x1C) = 0;
        if (net_request_check_timeout(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    *(u8 *)menu = 0;
    clan[0xA0] = 0;
    if (ok != 0) {
        temp_v1 = *(s32 *)(clan + 0xA4);
        if (temp_v1 == -0x3DE) {
            var_v1 = 0x23;
        } else {
            if (temp_v1 == 0) {
                goto block_64;
            }
            var_v1 = 0x22;
        }
        *(s32 *)((u8 *)menu + 0x10) = var_v1;
        if (*(s32 *)((u8 *)menu + 0x14) == 0) {
            *(s32 *)((u8 *)menu + 0x14) = var_v1;
        }
        ok = 0;
    }
block_64:
    if (ok != 0 && clan[0x4F8] != 0 && clan[0x500] == 0) {
        ok = mp_clan_request_challenges(clan, clan[0x4F0], *(s32 *)(clan + 0x4F4));
    }
    return ok;
}
