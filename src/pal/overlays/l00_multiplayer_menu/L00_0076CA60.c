/* cflags: -fno-gcse */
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

extern u16 D_002218A0[];
extern u8 D_0015CDF0[];

void func_0011A9EC(void *, void *);
void func_0011AFC8(void *, void *, s32);
s32 func_0012E370(void);
long func_0012FEB0(s32, long);
s32 func_01ED5198(void *, void *, s32);
void func_0015B558(s32);
s32 func_0015B568(void);
void func_0015A080(void);
void func_0015B578(void);
s32 func_L00_00779A28(Ctx *c, s32 a);
Ent *func_L00_0077BAC0(s32 a, s32 b);

// Sends a request (func_01ED5198) and polls until arg0[0x58] is cleared, giving up on an error
// or when func_L00_00779A28 fails. On success it copies four bytes from arg0 + 0x2C into
// D_001721E0 + 0x144, stores arg0's id and flag there when they changed (or arg1 is set), and
// sets arg0[0x31]. Built with -fno-gcse: with GCSE the later blocks reuse the high half of
// D_001721E0's address from the loop, where retail loads it again.
s32 func_L00_0076CA60(u8 *arg0, s32 arg1) {
    Req r;
    Ctx *c;
    u8 *g;
    u8 *p;
    s32 ok;
    s32 a;
    char *name;
    Ent *e;
    u8 *q;

    c = D_002234A4;
    name = c->x64;
    r.x0 = D_002218A0[0];
    func_0011A9EC(r.x15, name);
    r.x28 = 1;
    r.x2C = 1;
    arg0[0x58] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B558(func_01ED5198(&r, D_0015CDF0, 0));
    g = (u8 *)&D_001721E0;
    ok = 1;
    while (arg0[0x58] != 0) {
        if (func_0015B568() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x14;
            if (c->x14 == 0) {
                c->x14 = 0x14;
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
    arg0[0x58] = 0;
    if ((u32)*(s32 *)(arg0 + 0x5C) >= 2) {
        c->x10 = 0x14;
        if (c->x14 == 0) {
            c->x14 = 0x14;
        }
        ok = 0;
    }
    if (ok != 0) {
        func_0011AFC8((u8 *)&D_001721E0 + 0x144, arg0 + 0x2C, 4);
        p = (u8 *)&D_001721E0;
        p[0x148] = 0;
        a = *(s32 *)arg0;
        if (a == -1) {
            p[0x144] = 0;
        }
        if (*(s32 *)(p + 0x184) != a || p[0x181] != arg0[0x30] || arg1 != 0) {
            q = (u8 *)&D_001721E0;
            *(s32 *)(q + 0x184) = a;
            q[0x181] = arg0[0x30];
            func_0015B578();
        }
        if (arg0[0x30] != 0) {
            arg0[0x31] = 1;
        } else {
            e = func_L00_0077BAC0(((Ctx *)D_002234A4)->x5C, *(s32 *)(arg0 + 0x34));
            arg0[0x31] = e != 0 && e->x40 != 0;
        }
    }
    return ok;
}
