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
} Ctx;

typedef struct Blk9C {
    s32 w[0x27];
} Blk9C;

typedef struct Req {
    Blk9C x0;
    u8 x9C[0x10C - 0x9C];
    s32 x10C;
    void *x110;
    void *x114;
    void *x118;
} Req;

typedef struct Req2 {
    u8 pad0[0x14];
    s32 x14;
    u8 pad18[0x8];
} Req2;

char *func_0011A9EC(void *, void *);
void *func_0011A518(void *, s32, s32);
s32 func_0012E370(void);
long func_0012FEB0(s32, long);
s32 func_01ED5E08(void *, void *, s32);
s32 func_01ED6258(void *);
void func_0015B558(s32);
s32 func_0015B568(void);
void func_0015A080(void);
void func_0015B2C8();
void func_0015B2D0();
void func_001626A0(void *);
void func_00161AA8(s32);
s32 func_01E9E918(s32, s32);
s32 func_L00_00779A28(Ctx *c, s32 a);
void func_L00_0077F1A0(u8 *);
void func_L00_0077F1B0();
extern s32 D_00212164[];

s32 func_L00_0077F218(u8 *st, Blk9C *src, s32 flag)
{
    Req r;
    s32 out[4];
    Req2 q;
    Ctx *c;
    u8 *g;
    u8 *p;
    s32 ok;
    s32 tries;

    c = D_002234A4;
    c->x1C = 1;
    func_0015A080();
    c->x1C = 0;
    func_0011A518(&r, 0, 0x11C);
    r.x0 = *src;
    r.x10C = 0xFF;
    r.x110 = func_L00_0077F1B0;
    r.x114 = func_0015B2C8;
    r.x118 = func_0015B2D0;
    if (flag != 0) {
        func_001626A0(r.x9C);
    }
    ok = 1;
    tries = 1;
    if (st[0x11E] == 0) {
        do {
            g = (u8 *)&D_001721E0;
            st[0x11D] = 1;
            c->x0 = 1;
            c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
            func_0015B558(func_01ED5E08(&r, out, 0));
            while (st[0x11D] != 0) {
                if (func_0015B568() != 0 || *(s32 *)(g + 0x2C4) != 0) {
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
            st[0x11D] = 0;
        } while (tries++ < 4 && st[0x11E] == 0);
    }
    if (ok != 0) {
        if (st[0x11E] == 0) {
            c->x10 = 0x59;
            if (c->x14 == 0) {
                c->x14 = 0x59;
            }
            ok = 0;
        } else {
            c->x10 = 0;
            c->x14 = 0;
            func_L00_0077F1A0(st);
        }
        if (ok != 0) {
            func_0011A9EC(&q, st);
            q.x14 = 1;
            func_0015B558(func_01ED6258(&q));
            if (func_0015B568() != 0) {
                c->x10 = 4;
                if (c->x14 == 0) {
                    c->x14 = 4;
                }
                ok = 0;
            }
            if (ok != 0 && flag != 0) {
                func_00161AA8(6);
                D_00212164[0] = 0;
                p = (u8 *)&D_001721E0;
                func_01E9E918(*(s32 *)(p + 0xC), 0);
                p[0x265] = 1;
            }
        }
    }
    return ok;
}
