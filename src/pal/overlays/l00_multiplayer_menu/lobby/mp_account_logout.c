#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Sub {
    u8 pad0[0x5];
    u8 x5;
    u8 pad6[0xE];
    u8 x14;
    u8 pad15[0x153];
    u8 x168;
} Sub;

typedef struct Ctx {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    u8 pad18[4];
    u8 x1C;
    u8 pad1D[0x27];
    Sub *x44;
    Sub *x48;
    u8 pad4C[0x14];
    Sub *x60;
    char *x64;
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x1B];
} Req;

typedef struct Profile {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0x28C];
    s32 x2C4;
} Profile;

extern Profile online_session_state_pal;
extern u16 mp_account_message_id[];
extern u8 D_0015CC38[];

char *libc_strcpy(char *, char *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_15(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);

// Sends a request and waits for its reply, giving up on an error or a
// timeout (error 0xB); a set x12C also fails unless flag is set. Then clears
// the request state and returns whether it succeeded.
s32 mp_account_logout(u8 *st, s32 flag) {
    Req r;
    Ctx *c;
    s32 ok;

    r.x0 = mp_account_message_id[0];
    c = mp_session_pal;
    libc_strcpy(r.x15, c->x64);
    st[0x2D] = 1;
    c->x0 = 1;
    ok = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_15(&r, D_0015CC38, 0));
    while (st[0x2D] != 0) {
        if (net_get_last_result() != 0 || online_session_state_pal.x2C4 != 0) {
            c->x10 = 0xB;
            if (c->x14 == 0) {
                c->x14 = 0xB;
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
    st[0x2D] = 0;
    if (ok != 0) {
        if (*(s32 *)(st + 0x12C) != 0 && flag == 0) {
            c->x10 = 0xB;
            if (c->x14 == 0) {
                c->x14 = 0xB;
            }
            ok = 0;
        }
        if (flag != 0) {
            net_set_last_result_pal(0);
        }
        if (ok != 0) {
            c->x10 = 0;
            c->x14 = 0;
        }
    }
    c->x60->x168 = 0;
    c->x44->x14 = 0;
    c->x48->x5 = 0;
    *(s32 *)st = -1;
    online_session_state_pal.x34 = -1;
    return ok;
}
