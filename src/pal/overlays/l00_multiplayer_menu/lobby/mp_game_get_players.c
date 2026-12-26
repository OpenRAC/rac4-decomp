#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "pal/l00_request_header.h"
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

extern u8 D_0015D110[];

char *libc_strcpy(void *, void *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_2f(void *, void *, s32);
void net_set_last_result_pal(s32);
s32 net_get_last_result(void);
void net_run_wait_update_callback_pal(void);
s32 net_request_check_timeout_pal(Ctx *c, s32 a);

/* Requests the player list for game game_id, waits for the reply and returns the entry array with
   its count in arg2, or 0 on failure. */
u8 *mp_game_get_players(u8 *game, s32 game_id, s32 *out) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;

    c = mp_session_pal;
    *(s32 *)(game + 0x1B00) = 0;
    r.x0 = mp_game_request_header[0];
    libc_strcpy(r.x15, c->x64);
    r.x28 = game_id;
    game[0x20] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result_pal(net_send_request_1_2f(&r, D_0015D110, 0));
    g = (u8 *)&online_session_state_pal;
    ok = 1;
    while (game[0x20] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x39;
            if (c->x14 == 0) {
                c->x14 = 0x39;
            }
            ok = 0;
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
    game[0x20] = 0;
    v = *(s32 *)(game + 0x24);
    if (v == 1) {
        *(s32 *)(game + 0x1B00) = 0;
        goto zero;
    }
    if (v == -0x3DF || v == -0x3D1) {
        v = 0x3F;
    } else if (v >= 0) {
        v = 0;
        goto done;
    } else {
        v = 0x39;
    }
    c->x10 = v;
    if (c->x14 == 0) {
        c->x14 = v;
    }
    ok = 0;
zero:
    v = 0;
done:
    *out = 0;
    if (ok != 0) {
        *out = *(s32 *)(game + 0x1B00);
        v = (s32)(game + 0x1B04);
    }
    return (u8 *)v;
}
