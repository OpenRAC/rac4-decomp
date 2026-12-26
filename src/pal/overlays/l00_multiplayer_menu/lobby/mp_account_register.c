#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Ctx {
    u8 is_waiting;
    u8 pad1[7];
    s32 request_start_time;
    u8 padC[4];
    s32 error_code;
    s32 first_error;
    u8 pad18[4];
    u8 is_pumping;
    u8 pad1D[0x47];
    char *session_key;
    void *x68;
} Ctx;

typedef struct Req {
    u16 message_id;
    u8 pad2[0x13];
    char session_key[0x13];
    s32 x28;
    char username[0x20];
    char password[0x20];
    u8 pad6C[0x4];
} Req;

extern u16 mp_account_message_id[];
extern u8 mp_account_register_reply[];

s32 mp_news_check_text_pal(void *, char *, s32);
char *libc_strcpy(void *, void *);
void text_to_utf8_n_mp_pal(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_09(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);

/* Checks the name and password characters (error 3 if bad), sends an account request with both
   and pumps the network until the reply; returns 1 on success, otherwise sets the lobby error
   (0xC, or 0xE for status -999). */
s32 mp_account_register(u8 *account, char *username, char *password) {
    Req request;
    Ctx *lobby;
    void *p;
    u8 *net;
    s32 success;
    s32 status;
    s32 e;

    lobby = mp_session_pal;
    p = lobby->x68;
    if (mp_news_check_text_pal(p, username, 0) == 0 || mp_news_check_text_pal(p, password, 0) == 0) {
        lobby->error_code = 3;
        if (lobby->first_error == 0) {
            lobby->first_error = 3;
        }
        return 0;
    }
    request.message_id = mp_account_message_id[0];
    libc_strcpy(request.session_key, lobby->session_key);
    request.x28 = 1;
    text_to_utf8_n_mp_pal(request.username, username, 0x20);
    text_to_utf8_n_mp_pal(request.password, password, 0x20);
    account[0x29] = 1;
    lobby->is_waiting = 1;
    lobby->request_start_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_09(&request, mp_account_register_reply, 0));
    net = (u8 *)&online_session_state_pal;
    success = 1;
    while (account[0x29] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            lobby->error_code = 0xC;
            if (lobby->first_error == 0) {
                lobby->first_error = 0xC;
            }
            success = 0;
            break;
        }
        lobby->is_pumping = 1;
        net_run_wait_update_callback_pal();
        lobby->is_pumping = 0;
        if (net_request_check_timeout_pal(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby->is_waiting = 0;
    account[0x29] = 0;
    if (success != 0) {
        status = *(s32 *)(account + 0x48);
        if (status != 0) {
            if (status == -0x3E7) {
                lobby->error_code = 0xE;
                if (lobby->first_error == 0) {
                    lobby->first_error = 0xE;
                }
            } else {
                lobby->error_code = 0xC;
                if (lobby->first_error == 0) {
                    lobby->first_error = 0xC;
                }
            }
            success = 0;
        }
    }
    if (success != 0) {
        lobby->error_code = 0;
        lobby->first_error = 0;
    }
    return success;
}
