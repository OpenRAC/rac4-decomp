#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern void libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_6e(u8 *obj, s32 arg1, s32 arg2);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 mp_clan_request_messages(void *);
extern s32 net_request_check_timeout(void *, s32);
extern u16 mp_clan_request_header[];
extern void *mp_session;
extern u8 online_session_state_short[];
extern void net_forward_clan_post_message_reply(void);

/* Posts a new clan message and waits for the reply, then requests the message list again.
   Returns 0 on failure. */
s32 mp_clan_post_message(u8 *clan, s32 text) {
    u8 request[0xF0];
    u8 *menu;
    u8 *s0;
    u8 *tab;
    void *a1v;
    s32 ok;
    s32 one;
    s32 v;
    s32 v1;

    menu = mp_session;
    a1v = *(void **)(menu + 0x64);
    *(u16 *)request = mp_clan_request_header[0];
    libc_strcpy(request + 0x15, a1v);
    s0 = request + 0x26;
    libc_memset(s0, 0, 0xC8);
    text_to_utf8_n_mp((s32)s0, text, 0xC8);
    clan[0x78] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_6e(request, (s32)net_forward_clan_post_message_reply, 0));
    tab = online_session_state_short;
    ok = 1;
    one = 1;
    while (clan[0x78] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(tab + 0x2C4) != 0) {
            *(s32 *)(menu + 0x10) = 0x1D;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x1D;
            }
            ok = 0;
            break;
        }
        menu[0x1C] = one;
        net_run_wait_update_callback();
        menu[0x1C] = 0;
        if (net_request_check_timeout(menu, 1) != 0) {
            continue;
        }
        ok = 0;
        break;
    }
    menu[0] = 0;
    clan[0x78] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0x7C);
        if (v == -0x3DE) {
            v1 = 0x23;
        } else if (v != 0) {
            v1 = 0x1D;
        } else {
            goto done;
        }
        *(s32 *)(menu + 0x10) = v1;
        if (*(s32 *)(menu + 0x14) == 0) {
            *(s32 *)(menu + 0x14) = v1;
        }
        ok = 0;
done:
        if (ok != 0 && clan[0x408] != 0 && clan[0x410] == 0) {
            ok = mp_clan_request_messages(clan);
        }
    }
    return ok;
}
