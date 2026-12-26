#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_1_47(s8 *arg0, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 D_00221928[];
extern s32 mp_session;
extern u8 online_session_state_short[];
extern void net_forward_news_get_license_reply();

/* Requests a license document and waits until all its parts arrive. Returns the assembled text,
   or null with menu error 0x5F or 0x60. */
u8 *mp_news_get_license(u8 *news, s32 policy_type) {
    u8 *lobby = (u8 *)mp_session;
    s32 request[12];
    u8 *net;
    char *name = *(char **)(lobby + 0x64);
    s32 success;
    s32 status;
    s32 error;
    u8 *text;

    *(u16 *)request = D_00221928[0];
    libc_strcpy((char *)request + 0x15, name);
    request[10] = policy_type;
    news[0x60] = 1;
    *(s32 *)(news + 0x68) = 0;
    lobby[0] = 1;
    *(s32 *)(lobby + 8) = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_47((s8 *)request, (s32)net_forward_news_get_license_reply, 0));
    net = online_session_state_short;
    success = 1;
    while (news[0x60] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x5F;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x5F;
            }
            success = 0;
            break;
        }
        lobby[0x1C] = 1;
        net_run_wait_update_callback();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby[0] = 0;
    text = 0;
    news[0x60] = 0;
    if (success != 0) {
        status = *(s32 *)(news + 0x64);
        if (status == -0x3DD) {
            error = 0x60;
        } else if (status != 0) {
            error = 0x5F;
        } else {
            goto done;
        }
        *(s32 *)(lobby + 0x10) = error;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = error;
        }
        success = 0;
    done:
        text = success ? news + 0x6C : 0;
    }
    return text;
}
