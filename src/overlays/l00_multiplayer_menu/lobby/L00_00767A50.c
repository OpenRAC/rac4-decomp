/* cflags: -fno-gcse */
#include "common.h"
#include "profile_00172160.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Ctx {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    u8 pad18[4];
    u8 x1C;
    u8 pad1D[0x3F];
    s32 x5C;
    u8 pad60[4];
    char *x64;
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    s32 x2C;
} Req;

typedef struct Ent {
    u8 pad0[0x40];
    s32 x40;
} Ent;

extern void *mp_session;
extern u16 D_002217E0[];
extern u8 D_0015CDE0[];

void libc_strcpy(void *, void *);
void libc_strncpy(void *, void *, s32);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_7c(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void func_0015A050(void);
void func_0015B568(void);
s32 net_request_check_timeout(Ctx *c, s32 a);
Ent *func_L00_007766E8(s32 a, s32 b);

/* Requests the player's clan information and waits for the reply, returning 0 on a network error
   or cancel. On success it copies the four-byte clan tag into the network state, saves the clan
   id and leader flag there when they changed (or when force is set), and sets the flag at
   clan+0x31. */
// Sends a request (`net_send_request_1_7c`) and polls until clan[0x58] is cleared, giving up on an error
// or when `net_request_check_timeout` fails. On success it copies four bytes from clan + 0x2C into
// `online_session_state` + 0x144, stores clan's id and flag there when they changed (or force is set), and
// sets clan[0x31]. Built with -fno-gcse: with GCSE the later blocks reuse the high half of
// `online_session_state`'s address from the loop, where retail loads it again.
s32 func_L00_00767A50(u8 *clan, s32 force) {
    Req request;
    Ctx *menu;
    u8 *g;
    u8 *p;
    s32 ok;
    s32 a;
    char *name;
    Ent *e;
    u8 *q;

    menu = mp_session;
    name = menu->x64;
    request.x0 = D_002217E0[0];
    libc_strcpy(request.x15, name);
    request.x28 = 1;
    request.x2C = 1;
    clan[0x58] = 1;
    menu->x0 = 1;
    menu->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_7c(&request, D_0015CDE0, 0));
    g = (u8 *)&online_session_state;
    ok = 1;
    while (clan[0x58] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            menu->x10 = 0x14;
            if (menu->x14 == 0) {
                menu->x14 = 0x14;
            }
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
    clan[0x58] = 0;
    if ((u32)*(s32 *)(clan + 0x5C) >= 2) {
        menu->x10 = 0x14;
        if (menu->x14 == 0) {
            menu->x14 = 0x14;
        }
        ok = 0;
    }
    if (ok != 0) {
        libc_strncpy((u8 *)&online_session_state + 0x144, clan + 0x2C, 4);
        p = (u8 *)&online_session_state;
        p[0x148] = 0;
        a = *(s32 *)clan;
        if (a == -1) {
            p[0x144] = 0;
        }
        if (*(s32 *)(p + 0x184) != a || p[0x181] != clan[0x30] || force != 0) {
            q = (u8 *)&online_session_state;
            *(s32 *)(q + 0x184) = a;
            q[0x181] = clan[0x30];
            func_0015B568();
        }
        if (clan[0x30] != 0) {
            clan[0x31] = 1;
        } else {
            e = func_L00_007766E8(((Ctx *)mp_session)->x5C, *(s32 *)(clan + 0x34));
            clan[0x31] = e != 0 && e->x40 != 0;
        }
    }
    return ok;
}
