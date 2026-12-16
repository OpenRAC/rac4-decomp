/* cflags: -fno-thread-jumps */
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

typedef struct Bytes64 {
    u8 b[0x40];
} Bytes64;

typedef struct Req {
    u8 pad0[0x38];
    Bytes64 x38;
    u8 pad78[0x10C - 0x78];
    s32 x10C;
    void *x110;
    s32 x114;
    s32 x118;
    u8 pad11C[4];
} Req;

char *func_0011A9EC(void *, void *);
void *func_0011A518(void *, s32, s32);
s32 func_0012E370(void);
long func_0012FEB0(s32, long);
void func_01ED7B80(void *, s32, void *, s32, s32);
void func_01EE325C(void *);
s32 func_01ED5E08(void *, void *, s32);
void func_0015B548(s32);
s32 func_0015B558(void);
void func_0015A050(void);
s32 func_L00_00774650(Ctx *c, s32 a);
void func_L00_00779DC0(u8 *);
void func_L00_00779DD0();

s32 func_L00_00779B20(u8 *st, char *name, s32 id)
{
    Req r;
    Bytes64 buf;
    s32 out[4];
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 tries;

    if (name != 0) {
        func_0011A9EC(st + 0x11, name);
    }
    if (id != -1) {
        *(s32 *)(st + 0x94) = id;
    }
    c = D_002233A4;
    func_01ED7B80(&r, 0, st + 0x11, *(s32 *)(st + 0x94), 1);
    r.x10C = 0xFF;
    r.x110 = func_L00_00779DD0;
    r.x114 = 0;
    r.x118 = 0;
    if (st[0x11C] != 0) {
        func_01EE325C(&buf);
    } else {
        func_0011A518(&buf, 0, 0x40);
    }
    st[0x120] = 0;
    r.x38 = buf;
    g = (u8 *)&D_00172160;
    ok = 1;
    tries = 1;
    do {
        c->x1C = 1;
        func_0015A050();
        c->x1C = 0;
        st[0x11F] = 1;
        func_0015B548(func_01ED5E08(&r, out, 0));
        c->x0 = 1;
        c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
        while (st[0x11F] != 0) {
            if (func_0015B558() != 0 || *(s32 *)(g + 0x2C4) != 0) {
                c->x10 = 0x5A;
                if (c->x14 == 0) {
                    c->x14 = 0x5A;
                }
                ok = 0;
                break;
            }
            c->x1C = 1;
            func_0015A050();
            c->x1C = 0;
            if (st[0x11F] == 0) {
                goto out;
            }
            if (func_L00_00774650(c, 1) == 0) {
                ok = 0;
                goto out;
            }
        }
    out:
        c->x0 = 0;
        st[0x11F] = 0;
    } while (tries++ < 4 && st[0x120] == 0 && ok != 0);
    if (st[0x120] != 0) {
        c->x10 = 0;
        c->x14 = 0;
        func_L00_00779DC0(st);
        ok = 1;
    } else {
        c->x10 = 0x5A;
        if (c->x14 == 0) {
            c->x14 = 0x5A;
        }
        ok = 0;
    }
    return ok;
}
