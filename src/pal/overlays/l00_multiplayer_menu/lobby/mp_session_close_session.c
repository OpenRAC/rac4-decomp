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
} Req;

extern u16 mp_session_message_header[];
extern u8 D_0015D480[];

char *libc_strcpy(void *, void *);
s32 net_lobby_has_connection(void);
s32 net_lobby_clear_connected(s32);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_05(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);
s32 mp_session_disconnect(u8 *p);
void mp_lobby_reset_pal(Ctx *c);

/* Closes the lobby session and waits for the reply, optionally resetting the lobby. Returns 0
   and records menu error 7 or 0x56 on failure. */
s32 mp_session_close_session(u8 *session, s32 reset_lobby) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;

    c = mp_session_pal;
    if (net_lobby_has_connection() != 0 && net_lobby_clear_connected(1) != 0) {
        c->x10 = 7;
        if (c->x14 == 0) {
            c->x14 = 7;
        }
        return 0;
    }
    r.x0 = mp_session_message_header[0];
    libc_strcpy(r.x15, c->x64);
    session[0x154] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_05(&r, D_0015D480, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (session[0x154] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x56;
            if (c->x14 == 0) {
                c->x14 = 0x56;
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
    session[0x154] = 0;
    if (ok != 0 && *(s32 *)(session + 0x170) < 0) {
        c->x10 = 0x56;
        if (c->x14 == 0) {
            c->x14 = 0x56;
        }
        ok = 0;
    }
    if (session[0x11E] != 0 && mp_session_disconnect(session) == 0) {
        ok = 0;
    }
    if (reset_lobby != 0) {
        mp_lobby_reset_pal(c);
    }
    return ok;
}
