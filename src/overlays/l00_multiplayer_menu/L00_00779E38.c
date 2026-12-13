#include "common.h"
extern void *D_002233A4;
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct Type4 {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} Type4;
extern Type4 D_00172160;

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
void func_0015B548(s32);
s32 func_0015B558(void);
void func_0015A050(void);
void func_0015B2B8();
void func_0015B2C0();
void func_00162698(void *);
void func_00161A98(s32);
s32 func_01E9E918(s32, s32);
s32 func_L00_00774650(Ctx *c, s32 a);
void func_L00_00779DC0(u8 *);
void func_L00_00779DD0();
extern s32 D_002120E4[];

s32 func_L00_00779E38(u8 *st, Blk9C *src, s32 flag)
{
    Req r;
    s32 out[4];
    Req2 q;
    Ctx *c;
    u8 *g;
    u8 *p;
    s32 ok;
    s32 tries;

    c = D_002233A4;
    c->x1C = 1;
    func_0015A050();
    c->x1C = 0;
    func_0011A518(&r, 0, 0x11C);
    r.x0 = *src;
    r.x10C = 0xFF;
    r.x110 = func_L00_00779DD0;
    r.x114 = func_0015B2B8;
    r.x118 = func_0015B2C0;
    if (flag != 0) {
        func_00162698(r.x9C);
    }
    ok = 1;
    tries = 1;
    if (st[0x11E] == 0) {
        do {
            g = (u8 *)&D_00172160;
            st[0x11D] = 1;
            c->x0 = 1;
            c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
            func_0015B548(func_01ED5E08(&r, out, 0));
            while (st[0x11D] != 0) {
                if (func_0015B558() != 0 || *(s32 *)(g + 0x2C4) != 0) {
                    ok = 0;
                    break;
                }
                c->x1C = 1;
                func_0015A050();
                c->x1C = 0;
                if (func_L00_00774650(c, 1) == 0) {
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
            func_L00_00779DC0(st);
        }
        if (ok != 0) {
            func_0011A9EC(&q, st);
            q.x14 = 1;
            func_0015B548(func_01ED6258(&q));
            if (func_0015B558() != 0) {
                c->x10 = 4;
                if (c->x14 == 0) {
                    c->x14 = 4;
                }
                ok = 0;
            }
            if (ok != 0 && flag != 0) {
                func_00161A98(6);
                D_002120E4[0] = 0;
                p = (u8 *)&D_00172160;
                func_01E9E918(*(s32 *)(p + 0xC), 0);
                p[0x265] = 1;
            }
        }
    }
    return ok;
}
