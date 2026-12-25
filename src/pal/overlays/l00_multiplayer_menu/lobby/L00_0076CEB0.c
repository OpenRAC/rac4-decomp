#include "request_status.h"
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
    char x2C[0x20];
} Req;

#include "pal/l00_request_template.h"
extern u8 D_0015CD28[];

void libc_strcpy(void *, void *);
s32 func_00146D10(void);
void func_L00_005C2930(char *dst, char *src, s32 n);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 lobby_send_request_54(void *, void *, s32);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);
s32 func_L00_0076CA60(u8 *p, s32 a);

/* Asks the server to create a clan with the given name and waits for the reply, then reloads the
   clan on success. Returns 0 on failure, recording the matching error code. */
s32 func_L00_0076CEB0(u8 *clan, char *clan_name) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;
    char *name;

    c = D_002234A4;
    name = c->x64;
    r.x0 = D_L00_002218A0[0];
    libc_strcpy(r.x15, name);
    r.x28 = func_00146D10();
    func_L00_005C2930(r.x2C, clan_name, 0x20);
    clan[0x60] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(lobby_send_request_54(&r, D_0015CD28, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (clan[0x60] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x15;
            if (c->x14 == 0) {
                c->x14 = 0x15;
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
    clan[0x60] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0x64);
        if (v == -0x3CA) {
            v = 0x18;
        } else if (v == -0x3E0) {
            v = 0x24;
        } else if (v != 0) {
            v = 0x15;
        } else {
            goto skip;
        }
        c->x10 = v;
        if (c->x14 == 0) {
            c->x14 = v;
        }
        ok = 0;
    skip:
        if (ok != 0) {
            ok = func_L00_0076CA60(clan, 0);
        }
    }
    return ok;
}
