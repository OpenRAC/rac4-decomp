#include "common.h"
/* PAL level 00 pointer; the pointed-to layout remains unclassified. */
extern void *D_002233A4;
/* The byte member is an object-representation view of the existing opaque region. */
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
typedef char Type4RegionSizeCheck[(sizeof(union Type4Region20) == 0x208) ? 1 : -1];
typedef char Type4ViewSizeCheck[(sizeof(Type4) == 0x8B0) ? 1 : -1];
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

extern u16 D_00221830[];
extern u8 D_0015D218[];

char *func_0011A9EC(void *, void *);
s32 func_0012E370(void);
long func_0012FEB0(s32, long);
s32 func_01ED7320(void *, void *, s32);
void func_0015B548(s32);
s32 func_0015B558(void);
void func_0015A050(void);
s32 func_L00_00774650(Ctx *c, s32 a);
s32 func_L00_00771888(u8 *st);
s32 func_L00_00771028(u8 *st);

s32 func_L00_00771528(u8 *st, s32 id) {
    Req r;
    char *n;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;

    c = D_002233A4;
    n = c->x64;
    r.x0 = D_00221830[0];
    func_0011A9EC(r.x15, n);
    r.x28 = id;
    st[0x1C] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED7320(&r, D_0015D218, 0));
    g = (u8 *)&D_00172160;
    ok = 1;
    while (st[0x1C] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x42;
            if (c->x14 == 0) {
                c->x14 = 0x42;
            }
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
    st[0x1C] = 0;
    if (ok != 0) {
        v = *(s32 *)(st + 0x20);
        if (v == -0x3DD) {
            ok = 0;
        } else if (v == -0x3DC) {
            c->x10 = 0x42;
            if (c->x14 == 0) {
                c->x14 = 0x42;
            }
        }
        if (ok != 0) {
            ok = func_L00_00771888(st);
            if (ok != 0) {
                ok = func_L00_00771028(st);
            }
        }
    }
    return ok;
}
