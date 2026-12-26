#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 is_waiting;
    u8 pad01[7];
    s32 request_start_time;
    u8 pad0C[4];
    s32 error_code;
    s32 first_error;
    u8 pad18[4];
    u8 is_pumping;
    u8 pad1D[0x47];
    char *session_key;
} MpSession;

typedef struct {
    u16 words[5];
} Type2;

typedef struct {
    u16 message_id;
    u8 pad02[0x13];
    char session_key[0x11];
    Type2 f26;
    u8 pad30[0x116];
} AccountMessage;

extern u16 mp_account_message_id[];
extern Type2 str_anonymous;
extern void *mp_session;
extern u8 online_session_state_short[];

extern void libc_memset(void *, s32, s32);
extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32);
extern s32 net_get_last_result(void);
extern void net_forward_account_login_reply(void);
extern s32 net_send_request_1_19(u8 *, s32, s32);
extern s32 net_request_check_timeout(u8 *, s32);

/* Starts a menu request, polls for completion, and updates the shared status. */
s32 mp_account_anonymous_login(u8 *arg0)
{
    AccountMessage req;
    MpSession *state;
    u8 *profile;
    s32 ok;

    state = mp_session;
    libc_memset(&req, 0, sizeof(req));
    req.message_id = mp_account_message_id[0];
    libc_strcpy(req.session_key, state->session_key);
    req.f26 = str_anonymous;
    arg0[0x2C] = 1;
    state->is_waiting = 1;
    state->request_start_time = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_19((u8 *)&req, (s32)net_forward_account_login_reply, 0));
    profile = online_session_state_short;
    ok = 1;

    while (arg0[0x2C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(profile + 0x2C4) != 0) {
            state->error_code = 9;
            if (state->first_error == 0) {
                state->first_error = 9;
            }
            ok = 0;
            break;
        }
        state->is_pumping = 1;
        net_run_wait_update_callback();
        state->is_pumping = 0;
        if (net_request_check_timeout((u8 *)state, 1) == 0) {
            ok = 0;
            break;
        }
    }

    state->is_waiting = 0;
    arg0[0x2C] = 0;
    if (ok != 0) {
        if (*(s32 *)(arg0 + 0x68) != 0) {
            state->error_code = 9;
            if (state->first_error == 0) {
                state->first_error = 9;
            }
            ok = 0;
        }
    }
    if (ok != 0) {
        state->error_code = 0;
        state->first_error = 0;
    }
    return ok;
}
