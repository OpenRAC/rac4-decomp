#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Name24 {
    char s[0x18];
} Name24;

typedef struct State {
    u8 _p0[0x8];
    s32 connection;
    u8 _pC[0x14 - 0xC];
    s32 x14;
    u8 _p18[0x2C - 0x18];
    u16 x2C;
    u8 _p2E[0x30 - 0x2E];
    u16 x30;
    u8 _p32[0xFE - 0x32];
    char player_name[0x144 - 0xFE];
    char clan_tag[0x164 - 0x144];
    Name24 x164;
    u8 _p17C[0x258 - 0x17C];
    s32 x258;
    u8 _p25C[0x2C4 - 0x25C];
    s32 x2C4;
    u8 _p2C8[0x634 - 0x2C8];
    u8 awaits_join_reply;
    u8 _p635[0x7F8 - 0x635];
    u8 x7F8;
} State;

typedef struct Ctx {
    u8 busy;
    u8 _p1[7];
    s32 request_time;
    u8 _pC[4];
    s32 error_code;
    s32 first_error_code;
    u8 _p18[4];
    u8 in_wait_update;
    u8 _p1D[0x34 - 0x1D];
    s32 *x34;
} Ctx;

typedef struct Request {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    Name24 x10;
    s16 x28;
    s16 x2A;
    s16 x2C;
    s16 x2E;
    char x30[0x10];
    char x40[0x10];
    char x50[0x10];
} Request;

extern State online_session_state;
extern Ctx *mp_session;
extern s32 net_join_request_message_type;
extern char mp_game_join_name_format[];
extern char mp_game_join_long_name_format[];

extern char *libc_strcpy(char *, char *);
extern u32 libc_strlen(char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 net_get_last_result(void);
extern void net_run_wait_update_callback(void);
extern s32 net_request_check_timeout(Ctx *, s32);

/* Notes an error; the first one is kept. */
static __inline__ void set_error(Ctx *c, s32 error) {
    c->error_code = error;
    if (c->first_error_code == 0) {
        c->first_error_code = error;
    }
}

/* Sends the player's record (ids, two values, name, clan tag and settings) over the network,
   probably to the game host as a join request, and waits for the reply. Returns 0 when the
   connection is lost or the wait is canceled. */
s32 mp_game_send_join_request(s32 unused, s32 first, s32 second) {
    Request request;
    Ctx *menu;
    State *net;
    Name24 *name;
    s32 ok;

    ok = 1;
    menu = mp_session;
    request.x4 = *menu->x34;
    request.x0 = online_session_state.x14;
    request.x28 = online_session_state.x2C;
    request.x2C = online_session_state.x30;
    request.x2A = online_session_state.x2C;
    request.x2E = online_session_state.x30;
    request.xC = first;
    request.x8 = second;
    libc_strcpy(request.x30, online_session_state.player_name);
    libc_strcpy(request.x50, online_session_state.clan_tag);
    request.x50[4] = 0;
    if (libc_strlen(online_session_state.player_name) < 10) {
        libc_sprintf(request.x40, mp_game_join_name_format, online_session_state.player_name, 2);
    } else {
        libc_sprintf(request.x40, mp_game_join_long_name_format, online_session_state.player_name, 2);
    }
    name = &online_session_state.x164;
    request.x10 = *name;
    net = &online_session_state;
    net->awaits_join_reply = 1;
    if (net->x258 == 0) {
        dme_send_app(net->x7F8 | 0x50, net->connection, -1, net_join_request_message_type, 0x58, &request);
    }
    menu->busy = 1;
    menu->request_time = func_0012FEB0(timer_get_ticks(), 0x24000);
    while (net->awaits_join_reply != 0) {
        if (net_get_last_result() != 0) {
            set_error(menu, 0x30);
            ok = 0;
            break;
        }
        if (net->x2C4 != 0) {
            set_error(menu, 0x30);
            ok = 0;
            break;
        }
        menu->in_wait_update = 1;
        net_run_wait_update_callback();
        menu->in_wait_update = 0;
        if (net_request_check_timeout(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu->busy = 0;
    online_session_state.awaits_join_reply = 0;
    return ok;
}
