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
    char x30[0x20];
} Req;

extern u16 D_00221968[];
extern u8 D_0015D318[];

char *libc_strcpy(char *, char *);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
s32 net_send_request_1_39(void *, void *, s32);
void func_0015B558(s32);
s32 net_get_last_result(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);
void func_L00_005C2930(char *, char *, s32);

/* Looks up a player by name and waits for the reply. Returns the result block at +0x150, or NULL
   after recording error 0x47 or 0x48. */
u8 *func_L00_0077BE90(u8 *lookup, char *player_name) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;
    char *name;
    u8 *ret;

    c = D_002234A4;
    name = c->x64;
    r.x0 = D_00221968[0];
    libc_strcpy(r.x15, name);
    r.x28 = 1;
    func_L00_005C2930(r.x30, player_name, 0x20);
    lookup[0x14C] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(timer_get_ticks(), 0x24000);
    func_0015B558(net_send_request_1_39(&r, D_0015D318, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (lookup[0x14C] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x48;
            if (c->x14 == 0) {
                c->x14 = 0x48;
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
    lookup[0x14C] = 0;
    ret = NULL;
    if (ok != 0) {
        v = *(s32 *)(lookup + 0x168);
        if (v == -0x3DD) {
            v = 0x47;
        } else if (v != 0) {
            v = 0x48;
        } else {
            goto skip;
        }
        c->x10 = v;
        if (c->x14 == 0) {
            c->x14 = v;
        }
        ok = 0;
    skip:
        ret = ok ? lookup + 0x150 : NULL;
    }
    return ret;
}
