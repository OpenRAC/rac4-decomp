#include "common.h"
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
    u8 pad1D[0x47];
    char *x64;
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    char x2C[0x20];
} Req;

extern u16 D_002217E0[];
extern u8 D_0015CD68[];
extern Ctx *mp_session;
extern u8 online_session_state[];

void libc_strcpy(void *, void *);
void text_to_utf8_n_mp(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 lobby_send_request_5c(void *, void *, s32);
void net_set_last_result(s32);
s32 net_get_last_result(void);
void func_0015A050(void);
s32 net_request_check_timeout(Ctx *c, s32 a);
s32 func_L00_00767A50(u8 *p, s32 a);

/* Sends a member id and name to the server to hand that player the clan leadership (probably)
   and waits for the reply, then reloads the clan. Returns 0 on failure. */
s32 func_L00_00768240(u8 *clan, s32 member_id, char *member_name) {
    Req request;
    Ctx *menu;
    u8 *g;
    s32 ok;
    s32 v;
    char *name;

    menu = mp_session;
    name = menu->x64;
    request.x0 = D_002217E0[0];
    libc_strcpy(request.x15, name);
    request.x28 = member_id;
    text_to_utf8_n_mp(request.x2C, member_name, 0x20);
    clan[0x70] = 1;
    menu->x0 = 1;
    menu->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(lobby_send_request_5c(&request, D_0015CD68, 0));
    g = online_session_state;
    ok = 1;
    while (clan[0x70] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            menu->x10 = 0x16;
            if (menu->x14 == 0) {
                menu->x14 = 0x16;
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
    clan[0x70] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0x74);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x17;
        } else {
            goto skip;
        }
        menu->x10 = v;
        if (menu->x14 == 0) {
            menu->x14 = v;
        }
        ok = 0;
    skip:
        if (ok != 0) {
            ok = func_L00_00767A50(clan, 0);
        }
    }
    return ok;
}
