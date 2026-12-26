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
extern s32 net_send_request_1_68(u8 *obj, s32 arg1, s32 arg2);
extern s64 mp_clan_request_sent_invites(void *);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern void net_forward_clan_revoke_invite_reply(void);
extern u16 mp_clan_request_header[];
extern s32 mp_session;
extern u8 online_session_state[];

/* Withdraws the clan invitation sent to a player, waits for the reply and requests the sent
   invitations again. Returns 0 on failure. */
s64 mp_clan_revoke_invite(u8 *clan, s32 player_id) {
    u8 *menu = (u8 *)mp_session;
    s32 request[12];
    u8 *tbl;
    s32 busy;
    s64 ok = 1;
    s32 v;
    char *name;

    name = *(char **)(menu + 0x64);
    *(u16 *)request = mp_clan_request_header[0];
    libc_strcpy((u8 *)request + 0x15, name);
    request[10] = player_id;
    clan[0xC0] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_68((u8 *)request, (s32)net_forward_clan_revoke_invite_reply, 0));
    busy = 1;
    tbl = online_session_state;
    while (clan[0xC0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(tbl + 0x2C4) != 0) {
            *(s32 *)(menu + 0x10) = 0x1A;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x1A;
            }
            ok = 0;
            break;
        }
        menu[0x1C] = busy;
        net_run_wait_update_callback();
        menu[0x1C] = 0;
        if (net_request_check_timeout(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu[0] = 0;
    clan[0xC0] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0xC4);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x1A;
        } else {
            goto skip;
        }
        *(s32 *)(menu + 0x10) = v;
        if (*(s32 *)(menu + 0x14) == 0) {
            *(s32 *)(menu + 0x14) = v;
        }
        ok = 0;
skip:
        if (ok != 0 && clan[0x440] != 0 && clan[0x448] == 0) {
            ok = mp_clan_request_sent_invites(clan);
        }
    }
    return ok;
}
