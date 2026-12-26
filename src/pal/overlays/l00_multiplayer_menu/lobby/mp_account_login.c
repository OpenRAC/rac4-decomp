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
    char x46[0x20];
    u8 pad66[0xA];
} Req;

extern u16 mp_account_message_id[];
extern u8 D_0015CC10[];

char *libc_strncpy(void *, void *, s32);
char *libc_strcpy(void *, void *);
s32 libc_strlen(char *);
void text_to_utf8_n_mp_pal(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_07(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);

/* Sends the login request with the name and password and pumps the network until the reply. On
   success stores the account id in the object and network state and returns 1; otherwise sets
   the lobby error 9. */
s32 mp_account_login(u8 *st, char *name, char *pass) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;

    c = mp_session_pal;
    libc_strncpy(st + 4, name, 0x20);
    st[0x23] = 0;
    r.x0 = mp_account_message_id[0];
    libc_strcpy(r.x15, c->x64);
    text_to_utf8_n_mp_pal(r.x26, (char *)(st + 4), libc_strlen((char *)(st + 4)));
    text_to_utf8_n_mp_pal(r.x46, pass, 0x20);
    st[0x2C] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_07(&r, D_0015CC10, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (st[0x2C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 9;
            if (c->x14 == 0) {
                c->x14 = 9;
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
    st[0x2C] = 0;
    if (ok != 0 && *(s32 *)(st + 0x68) != 0) {
        c->x10 = 9;
        if (c->x14 == 0) {
            c->x14 = 9;
        }
        ok = 0;
    }
    if (ok != 0) {
        v = *(s32 *)(st + 0x6C);
        *(s32 *)st = v;
        *(s32 *)&online_session_state_pal.region20.bytes[0x14] = v;
        c->x10 = 0;
        c->x14 = 0;
    }
    return ok;
}
