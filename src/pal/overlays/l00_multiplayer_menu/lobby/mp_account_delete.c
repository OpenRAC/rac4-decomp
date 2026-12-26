#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x11];
    char x26[0x20];
    u8 pad46[0xA];
} Req;

extern u16 mp_account_message_id[];
extern u8 D_0015CBC0[];

s32 mp_account_login(u8 *st, char *name, char *pass);
char *libc_strcpy(void *, void *);
void text_to_utf8_n_mp_pal(char *dst, char *src, s32 n);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_1_13(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);
s32 mp_account_logout(u8 *st, s32 a);

/* Logs in, sends a request with the password for the logged-in account, waits for the reply,
   then logs out. Returns 1 on success, otherwise sets the lobby error 0xD; probably account
   deletion. */
s32 mp_account_delete(u8 *st, char *name, char *pass) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;

    c = mp_session_pal;
    ok = 1;
    if (mp_account_login(st, name, pass) == 0) {
        return 0;
    }
    r.x0 = mp_account_message_id[0];
    libc_strcpy(r.x15, c->x64);
    text_to_utf8_n_mp_pal(r.x26, pass, 0x20);
    st[0x2A] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_13(&r, D_0015CBC0, 0));
    g = (u8 *)&online_session_state_pal;
    while (st[0x2A] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0xD;
            if (c->x14 == 0) {
                c->x14 = 0xD;
            }
            ok = 0;
            break;
        }
        c->x1C = 1;
        net_run_wait_update_callback_pal();
        c->x1C = 0;
        if (net_request_check_timeout_pal(c, 1) == 0) {
            ok = 0;
            break;
        }
    }
    c->x0 = 0;
    st[0x2A] = 0;
    if (ok != 0 && *(s32 *)(st + 0x12C) != 0) {
        c->x10 = 0xD;
        if (c->x14 == 0) {
            c->x14 = 0xD;
        }
        ok = 0;
    }
    if (mp_account_logout(st, 1) == 0) {
        return 0;
    }
    if (ok != 0) {
        c->x10 = 0;
        c->x14 = 0;
    }
    return ok;
}
