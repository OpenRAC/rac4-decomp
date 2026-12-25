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
    char x15[0x11];
    char x26[0xC8];
} Req;

#include "pal/l00_request_template.h"
extern u8 D_0015CFF8[];

void libc_strcpy(void *, void *);
void func_L00_005C2930(char *dst, char *src, s32 n);
void *libc_memset(void *, s32, unsigned int);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_6e(void *, void *, s32);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);
s32 func_L00_0076EDF0(u8 *p);

/* Posts a new clan message and waits for the reply, then requests the message list again.
   Returns 0 on failure. */
s32 func_L00_0076D408(u8 *clan, char *text) {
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
    libc_memset(r.x26, 0, 0xC8);
    func_L00_005C2930(r.x26, text, 0xC8);
    clan[0x78] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_6e(&r, D_0015CFF8, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (clan[0x78] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x1D;
            if (c->x14 == 0) {
                c->x14 = 0x1D;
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
    clan[0x78] = 0;
    if (ok != 0) {
        v = *(s32 *)(clan + 0x7C);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x1D;
        } else {
            goto skip;
        }
        c->x10 = v;
        if (c->x14 == 0) {
            c->x14 = v;
        }
        ok = 0;
    skip:
        if (ok != 0 && clan[0x408] != 0 && clan[0x410] == 0) {
            ok = func_L00_0076EDF0(clan);
        }
    }
    return ok;
}
