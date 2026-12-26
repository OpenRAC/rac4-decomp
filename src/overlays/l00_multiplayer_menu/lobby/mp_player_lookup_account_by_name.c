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
extern s32 net_send_request_1_17(void *, void (*)(void), s32);
extern void net_forward_account_lookup_by_name_reply(void);
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern u16 mp_player_lookup_message_header[];
extern s32 mp_session;
extern u8 online_session_state_short[];

typedef struct {
    u16 header;
    u8 pad2[0x13];
    char session_key[0x11];
    char account_name[0x20];
    u8 pad46[0xA];
} MpAccountByNameRequest;

/* Starts a menu request, pumps it until completion, and returns its reply buffer on success. */
u8 *mp_player_lookup_account_by_name(u8 *arg0, s32 arg1) {
    MpAccountByNameRequest request;
    u8 *ctx;
    u8 *profile;
    s32 ok;
    s32 code;
    u8 *result;
    char *name;

    ctx = (u8 *)mp_session;
    name = *(char **)(ctx + 0x64);
    request.header = mp_player_lookup_message_header[0];
    libc_strcpy(request.session_key, name);
    text_to_utf8_n_mp((s32)request.account_name, arg1, 0x20);
    arg0[0x1C0] = 1;
    ctx[0] = 1;
    *(s32 *)(ctx + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_17(&request, net_forward_account_lookup_by_name_reply, 0));
    profile = online_session_state_short;
    ok = 1;
    while (arg0[0x1C0] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(profile + 0x2C4) != 0) {
            *(s32 *)(ctx + 0x10) = 0x48;
            if (*(s32 *)(ctx + 0x14) == 0) {
                *(s32 *)(ctx + 0x14) = 0x48;
            }
            ok = 0;
            break;
        }
        ctx[0x1C] = 1;
        net_run_wait_update_callback();
        ctx[0x1C] = 0;
        if (net_request_check_timeout(ctx, 1) == 0) {
            ok = 0;
            break;
        }
    }
    ctx[0] = 0;
    arg0[0x1C0] = 0;
    result = 0;
    if (ok != 0) {
        code = *(s32 *)(arg0 + 0x1E0);
        if (code == -0x3DD) {
            code = 0x47;
        } else if (code != 0) {
            code = 0x48;
        } else {
            goto done;
        }
        *(s32 *)(ctx + 0x10) = code;
        if (*(s32 *)(ctx + 0x14) == 0) {
            *(s32 *)(ctx + 0x14) = code;
        }
        ok = 0;
    done:
        result = ok ? arg0 + 0x1C4 : 0;
    }
    return result;
}
