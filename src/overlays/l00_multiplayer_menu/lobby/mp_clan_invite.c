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
extern s32 lobby_send_request_62(u8 *obj, s32 arg1, s32 arg2);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 mp_clan_request_sent_invites(void *);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 mp_clan_request_header[];
extern void *mp_session;
extern s32 online_session_state_short[];
extern char net_forward_clan_invite_reply[];

/* Invites a player to the clan with a message, waits for the reply and requests the sent
   invitations again. Returns 0 on failure. */
s32 mp_clan_invite(u8 *clan, s32 player_id, s32 message) {
    s32 request[62];
    s32 ok;
    u8 *menu;
    void *temp_a1;
    u16 temp_u16;
    s32 v1;
    s32 code;
    menu = (u8 *)mp_session;
    temp_u16 = mp_clan_request_header[0];
    temp_a1 = *(void **)(menu + 0x64);
    *(u16 *)request = temp_u16;
    libc_strcpy((u8 *)request + 0x15, temp_a1);
    request[10] = player_id;
    text_to_utf8_n_mp((s32)(request + 11), message, 0xC8);
    clan[0xB0] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(lobby_send_request_62((u8 *)request, (s32)net_forward_clan_invite_reply, 0));
    ok = 1;
    while (clan[0xB0] != 0) {
        if (net_get_last_result() != 0 || online_session_state_short[0xB1] != 0) {
            *(s32 *)(menu + 0x10) = 0x19;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x19;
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
    clan[0xB0] = 0;
    if (ok != 0) {
        v1 = *(s32 *)(clan + 0xB4);
        if (v1 == -0x3DE) {
            ok = 0;
        } else if (v1 == -0x3E6) {
            *(s32 *)(menu + 0x10) = 0xF;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0xF;
            }
            ok = 0;
        } else if (v1 == -0x3BC) {
            *(s32 *)(menu + 0x10) = 0xF;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0xF;
            }
            ok = 0;
        } else if (v1 != 0) {
            *(s32 *)(menu + 0x10) = 0x19;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x19;
            }
            ok = 0;
        }
        if (ok != 0 && clan[0x440] != 0 && clan[0x448] == 0) {
            ok = mp_clan_request_sent_invites(clan);
        }
    }
    return ok;
}
