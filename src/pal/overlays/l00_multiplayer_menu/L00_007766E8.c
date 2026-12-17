#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"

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
    void *x68;
} Ctx;

typedef struct Req {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    u8 pad2C[0x4];
} Req;

extern u16 D_002218F0[];
extern u8 D_0015D278[];

char *func_0011A9EC(void *, void *);
s32 func_0012E370(void);
long func_0012FEB0(s32, long);
s32 func_01ED73A0(void *, void *, s32);
void func_0015B558(s32);
s32 func_0015B568(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);
s32 func_L00_00776898(u8 *st);
s32 func_L00_00776038(u8 *arg0);

s32 func_L00_007766E8__pal(u8 *st, s32 arg1)
{
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;
    char *p;

    c = D_002234A4;
    p = c->x64;
    r.x0 = D_002218F0[0];
    func_0011A9EC(r.x15, p);
    r.x28 = arg1;
    st[0x24] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B558(func_01ED73A0(&r, D_0015D278, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (st[0x24] != 0) {
        if (func_0015B568() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x13;
            if (c->x14 == 0) {
                c->x14 = 0x13;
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
    st[0x24] = 0;
    if (ok != 0) {
        v = *(s32 *)(st + 0x28);
        if (v == -0x3DD) {
            ok = 0;
        } else if (v == -0x3DC) {
            c->x10 = 0x13;
            if (c->x14 == 0) {
                c->x14 = 0x13;
            }
        }
        if (ok != 0) {
            ok = func_L00_00776898(st);
            if (ok != 0) {
                ok = func_L00_00776038(st);
            }
        }
    }
    return ok;
}
