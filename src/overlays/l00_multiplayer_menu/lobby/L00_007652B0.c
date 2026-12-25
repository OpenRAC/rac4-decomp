#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"
extern struct Ctx *mp_session;
extern u8 online_session_state[];

typedef struct Ctx {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    u8 pad18[4];
    u8 x1C;
    u8 pad1D[0x47];
    char *x64;
    void *x68;
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    char x2C[0x20];
    char x4C[0x20];
    u8 pad6C[0x4];
} Req;

extern u16 mp_account_message_id[];
extern u8 D_0015CB88[];

s32 mp_news_check_text(void *, char *, s32);
char *libc_strcpy(void *, void *);
void text_to_utf8_n_mp(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_09(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void func_0015A050(void);
s32 net_request_check_timeout(Ctx *c, s32 a);

/* Checks the name and password characters (error 3 if bad), sends an account request with both
   and pumps the network until the reply; returns 1 on success, otherwise sets the lobby error
   (0xC, or 0xE for status -999). */
s32 func_L00_007652B0(u8 *account, char *username, char *password) {
    Req request;
    Ctx *lobby;
    void *p;
    u8 *net;
    s32 success;
    s32 status;

    lobby = mp_session;
    p = lobby->x68;
    if (mp_news_check_text(p, username, 0) == 0 || mp_news_check_text(p, password, 0) == 0) {
        lobby->x10 = 3;
        if (lobby->x14 == 0) {
            lobby->x14 = 3;
        }
        return 0;
    }
    request.x0 = mp_account_message_id[0];
    libc_strcpy(request.x15, lobby->x64);
    request.x28 = 1;
    text_to_utf8_n_mp(request.x2C, username, 0x20);
    text_to_utf8_n_mp(request.x4C, password, 0x20);
    account[0x29] = 1;
    lobby->x0 = 1;
    lobby->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_09(&request, D_0015CB88, 0));
    net = (u8 *)online_session_state;
    success = 1;
    while (account[0x29] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(net + 0x2C4) != 0) {
            lobby->x10 = 0xC;
            if (lobby->x14 == 0) {
                lobby->x14 = 0xC;
            }
            success = 0;
            break;
        }
        lobby->x1C = 1;
        func_0015A050();
        lobby->x1C = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby->x0 = 0;
    account[0x29] = 0;
    if (success != 0) {
        status = *(s32 *)(account + 0x48);
        if (status != 0) {
            if (status == -0x3E7) {
                lobby->x10 = 0xE;
                if (lobby->x14 == 0) {
                    lobby->x14 = 0xE;
                }
            } else {
                lobby->x10 = 0xC;
                if (lobby->x14 == 0) {
                    lobby->x14 = 0xC;
                }
            }
            success = 0;
        }
    }
    if (success != 0) {
        lobby->x10 = 0;
        lobby->x14 = 0;
    }
    return success;
}
