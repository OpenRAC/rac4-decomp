/* cflags: -fno-gcse */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Ctx {
    u8 busy;
    u8 pad1[7];
    s32 request_time;
    u8 padC[4];
    s32 error_code;
    s32 first_error_code;
    u8 pad18[4];
    u8 in_wait_update;
    u8 pad1D[0x3F];
    s32 x5C;
    u8 pad60[4];
    char *x64;
} Ctx;

typedef struct Req {
    u16 message_id;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    s32 x2C;
} Req;

typedef struct Ent {
    u8 pad0[0x40];
    s32 x40;
} Ent;

extern u16 mp_clan_request_header_full[];
extern u8 mp_clan_refresh_callback[];

void libc_strcpy(void *, void *);
void libc_strncpy(void *, void *, s32);
s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
s32 net_send_request_1_7c(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
void net_request_player_report(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);
Ent *mp_player_lookup_account_info(s32 a, s32 b);

/* Requests the player's clan information and waits for the reply, returning 0 on a network error
   or cancel. On success it copies the four-byte clan tag into the network state, saves the clan
   id and leader flag there when they changed (or when force is set), and sets the flag at
   clan+0x31. */
// Sends a request (`net_send_request_1_7c`) and polls until clan[0x58] is cleared, giving up on an error
// or when `net_request_check_timeout_pal` fails. On success it copies four bytes from clan + 0x2C into
// `online_session_state_pal` + 0x144, stores clan's id and flag there when they changed (or force is set), and
// sets clan[0x31]. Built with -fno-gcse: with GCSE the later blocks reuse the high half of
// `online_session_state_pal`'s address from the loop, where retail loads it again.
s32 mp_clan_refresh(u8 *clan, s32 force) {
    Req request;
    Ctx *menu;
    u8 *g;
    u8 *p;
    s32 ok;
    s32 a;
    char *name;
    Ent *e;
    u8 *q;

    menu = mp_session_pal;
    name = menu->x64;
    request.message_id = mp_clan_request_header_full[0];
    libc_strcpy(request.x15, name);
    request.x28 = 1;
    request.x2C = 1;
    clan[0x58] = 1;
    menu->busy = 1;
    menu->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_7c(&request, mp_clan_refresh_callback, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (clan[0x58] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            menu->error_code = 0x14;
            if (menu->first_error_code == 0) {
                menu->first_error_code = 0x14;
            }
            ok = 0;
            break;
        }
        menu->in_wait_update = 1;
        net_run_wait_update_callback_pal();
        menu->in_wait_update = 0;
        if (net_request_check_timeout_pal(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu->busy = 0;
    clan[0x58] = 0;
    if ((u32)*(s32 *)(clan + 0x5C) >= 2) {
        menu->error_code = 0x14;
        if (menu->first_error_code == 0) {
            menu->first_error_code = 0x14;
        }
        ok = 0;
    }
    if (ok != 0) {
        libc_strncpy((u8 *)&online_session_state_pal + 0x144, clan + 0x2C, 4);
        p = (u8 *)&online_session_state_pal;
        p[0x148] = 0;
        a = *(s32 *)clan;
        if (a == -1) {
            p[0x144] = 0;
        }
        if (*(s32 *)(p + 0x184) != a || p[0x181] != clan[0x30] || force != 0) {
            q = (u8 *)&online_session_state_pal;
            *(s32 *)(q + 0x184) = a;
            q[0x181] = clan[0x30];
            net_request_player_report();
        }
        if (clan[0x30] != 0) {
            clan[0x31] = 1;
        } else {
            e = mp_player_lookup_account_info(((Ctx *)mp_session_pal)->x5C, *(s32 *)(clan + 0x34));
            clan[0x31] = e != 0 && e->x40 != 0;
        }
    }
    return ok;
}
