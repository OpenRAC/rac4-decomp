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
    s32 x8;
    u8 _pC[0x14 - 0xC];
    s32 x14;
    u8 _p18[0x2C - 0x18];
    u16 x2C;
    u8 _p2E[0x30 - 0x2E];
    u16 x30;
    u8 _p32[0xFE - 0x32];
    char xFE[0x144 - 0xFE];
    char x144[0x164 - 0x144];
    Name24 x164;
    u8 _p17C[0x258 - 0x17C];
    s32 x258;
    u8 _p25C[0x2C4 - 0x25C];
    s32 x2C4;
    u8 _p2C8[0x634 - 0x2C8];
    u8 x634;
    u8 _p635[0x7F8 - 0x635];
    u8 x7F8;
} State;

typedef struct Ctx {
    u8 x0;
    u8 _p1[7];
    s32 x8;
    u8 _pC[4];
    s32 x10;
    s32 x14;
    u8 _p18[4];
    u8 x1C;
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
extern s32 D_0021DBE0;
extern char D_00221810[];
extern char D_00221818[];

extern char *libc_strcpy(char *, char *);
extern u32 libc_strlen(char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 net_get_last_result(void);
extern void func_0015A050(void);
extern s32 net_request_check_timeout(Ctx *, s32);

/* Notes an error; the first one is kept. */
static __inline__ void set_error(Ctx *c, s32 error) {
    c->x10 = error;
    if (c->x14 == 0) {
        c->x14 = error;
    }
}

/* Sends the player's record (ids, two values, name, clan tag and settings) over the network,
   probably to the game host as a join request, and waits for the reply. Returns 0 when the
   connection is lost or the wait is canceled. */
s32 func_L00_0076E838(s32 unused, s32 first, s32 second) {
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
    libc_strcpy(request.x30, online_session_state.xFE);
    libc_strcpy(request.x50, online_session_state.x144);
    request.x50[4] = 0;
    if (libc_strlen(online_session_state.xFE) < 10) {
        libc_sprintf(request.x40, D_00221810, online_session_state.xFE, 2);
    } else {
        libc_sprintf(request.x40, D_00221818, online_session_state.xFE, 2);
    }
    name = &online_session_state.x164;
    request.x10 = *name;
    net = &online_session_state;
    net->x634 = 1;
    if (net->x258 == 0) {
        dme_send_app(net->x7F8 | 0x50, net->x8, -1, D_0021DBE0, 0x58, &request);
    }
    menu->x0 = 1;
    menu->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    while (net->x634 != 0) {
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
        menu->x1C = 1;
        func_0015A050();
        menu->x1C = 0;
        if (net_request_check_timeout(menu, 1) == 0) {
            ok = 0;
            break;
        }
    }
    menu->x0 = 0;
    online_session_state.x634 = 0;
    return ok;
}
