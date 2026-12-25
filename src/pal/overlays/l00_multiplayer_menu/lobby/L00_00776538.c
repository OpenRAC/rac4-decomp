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
    s32 x28;
    u8 pad2C[4];
} Req;

extern u16 D_002218F0[];
extern u8 D_0015D228[];

char *libc_strcpy(void *, void *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_c2(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);
s32 func_L00_00776898(u8 *st);
s32 func_L00_00776038(u8 *st);

/* Asks the server to add account id to the ignore list, waits for the reply, then refreshes the
   list. Returns 0 on failure and records error 0x42. */
s32 func_L00_00776538(u8 *ignore, s32 account_id) {
    Req r;
    char *n;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;

    c = D_002234A4;
    n = c->x64;
    r.x0 = D_002218F0[0];
    libc_strcpy(r.x15, n);
    r.x28 = account_id;
    ignore[0x1C] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    func_0015B558(net_send_request_1_c2(&r, D_0015D228, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (ignore[0x1C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x42;
            if (c->x14 == 0) {
                c->x14 = 0x42;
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
    ignore[0x1C] = 0;
    if (ok != 0) {
        v = *(s32 *)(ignore + 0x20);
        if (v == -0x3DD) {
            ok = 0;
        } else if (v == -0x3DC) {
            c->x10 = 0x42;
            if (c->x14 == 0) {
                c->x14 = 0x42;
            }
        }
        if (ok != 0) {
            ok = func_L00_00776898(ignore);
            if (ok != 0) {
                ok = func_L00_00776038(ignore);
            }
        }
    }
    return ok;
}
