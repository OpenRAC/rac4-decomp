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
    char x15[0x13];
    s32 x28;
} Req;

extern u16 mp_buddies_message_header[];
extern u8 D_0015CCB0[];

char *libc_strcpy(char *, char *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_41(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);
s32 mp_buddies_wait_request(u8 *p);
s32 mp_buddies_request(u8 *p);

/* Sends a remove-buddy request for the account id and waits for the reply; on success fetches
   the list again. Returns 0 on timeout or rejection, setting error 0x13 for failures. */
s32 mp_buddies_remove(u8 *buddies, s32 account_id) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;
    char *name;

    c = mp_session_pal;
    name = c->x64;
    r.x0 = mp_buddies_message_header[0];
    libc_strcpy(r.x15, name);
    r.x28 = account_id;
    buddies[0x1C] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_41(&r, D_0015CCB0, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (buddies[0x1C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x13;
            if (c->x14 == 0) {
                c->x14 = 0x13;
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
    buddies[0x1C] = 0;
    if (ok != 0) {
        v = *(s32 *)(buddies + 0x20);
        if (v == -0x3DD) {
            ok = 0;
        } else if (v == -0x3DC) {
            c->x10 = 0x13;
            if (c->x14 == 0) {
                c->x14 = 0x13;
            }
        }
        if (ok != 0) {
            ok = mp_buddies_wait_request(buddies);
            if (ok != 0) {
                ok = mp_buddies_request(buddies);
            }
        }
    }
    return ok;
}
