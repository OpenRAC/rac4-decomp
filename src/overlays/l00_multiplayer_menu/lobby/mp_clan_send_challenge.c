#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u16 message_id;
    u8 pad2[0x13];
    char x15[0x13];
    s32 target_clan_id;
    char message[0xC8];
} Req;

extern void libc_strcpy(void *, void *);
extern void text_to_utf8_n_mp(char *, char *, s32);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_6a(void *, void *, s32);
extern s32 net_request_check_timeout(u8 *, s32);
extern s32 mp_clan_request_challenges(u8 *, s32, s32);
extern u16 mp_clan_request_header[];
extern u8 *mp_session;
extern s32 online_session_state[];
extern u8 mp_clan_send_challenge_callback[];

/* Sends a challenge with its message to another clan, waits for the reply and requests the
   challenge list again. Returns 0 on failure. */
s32 mp_clan_send_challenge(u8 *clan, s32 target_clan_id, char *message) {
    Req request;
    s32 ok;
    u8 *menu = mp_session;
    void *name = *(void **)(menu + 0x64);
    s32 v;

    request.message_id = mp_clan_request_header[0];
    libc_strcpy(request.x15, name);
    request.target_clan_id = target_clan_id;
    text_to_utf8_n_mp(request.message, message, 0xC8);
    clan[0x90] = 1;
    menu[0] = 1;
    *(s32 *)(menu + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_6a(&request, mp_clan_send_challenge_callback, 0));
    ok = 1;
    while (clan[0x90] != 0) {
        if (net_get_last_result() != 0 || online_session_state[0xB1] != 0) {
            *(s32 *)(menu + 0x10) = 0x20;
            if (*(s32 *)(menu + 0x14) == 0) {
                *(s32 *)(menu + 0x14) = 0x20;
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
    clan[0x90] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0x94);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x20;
        } else {
            goto skip;
        }
        *(s32 *)(menu + 0x10) = v;
        if (*(s32 *)(menu + 0x14) == 0) {
            *(s32 *)(menu + 0x14) = v;
        }
        ok = 0;
    skip:
        if (ok != 0 && clan[0x4F8] != 0 && clan[0x500] == 0) {
            ok = mp_clan_request_challenges(clan, clan[0x4F0], *(s32 *)(clan + 0x4F4));
        }
    }
    return ok;
}
