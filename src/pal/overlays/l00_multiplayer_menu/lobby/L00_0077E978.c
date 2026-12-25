#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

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

extern u16 D_002219D0[];
extern u8 D_0015D480[];

char *libc_strcpy(void *, void *);
s32 func_00161280(void);
s32 func_00161320(s32);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_05(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);
s32 func_L00_0077F558(u8 *p);
void func_L00_00778EF0(Ctx *c);

/* Closes the lobby session and waits for the reply, optionally resetting the lobby. Returns 0
   and records menu error 7 or 0x56 on failure. */
s32 func_L00_0077E978(u8 *session, s32 reset_lobby) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;

    c = D_002234A4;
    if (func_00161280() != 0 && func_00161320(1) != 0) {
        c->x10 = 7;
        if (c->x14 == 0) {
            c->x14 = 7;
        }
        return 0;
    }
    r.x0 = D_002219D0[0];
    libc_strcpy(r.x15, c->x64);
    session[0x154] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    func_0015B558(net_send_request_1_05(&r, D_0015D480, 0));
    g = (u8 *)&D_001721E0;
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
        func_0015A080();
        c->x1C = 0;
        if (func_L00_00779A28(c, 1) == 0) {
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
    if (session[0x11E] != 0 && func_L00_0077F558(session) == 0) {
        ok = 0;
    }
    if (reset_lobby != 0) {
        func_L00_00778EF0(c);
    }
    return ok;
}
