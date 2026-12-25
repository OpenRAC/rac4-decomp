#include "common.h"
#include "pal/global_002234A4.h"

typedef struct { u8 b[0x18]; } Block;

typedef struct Profile {
    u8 pad0[8];
    s32 x8;
    u8 padC[8];
    s32 x14;
    u8 pad18[0x14];
    u16 x2C;
    u8 pad2E[2];
    u16 x30;
    u8 pad32[0xCC];
    char xFE[0x46];
    char x144[0x20];
    u8 x164[0x18];
    u8 pad17C[0xDC];
    s32 x258;
    u8 pad25C[0x68];
    s32 x2C4;
    u8 pad2C8[0x36C];
    u8 x634;
    u8 pad635[0x1C3];
    u8 x7F8;
} Profile;

extern Profile D_001721E0;

typedef struct Ctx {
    u8 x0;
    u8 pad1[7];
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    u8 pad18[4];
    u8 x1C;
    u8 pad1D[0x17];
    s32 *x34;
} Ctx;

typedef struct Req {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    Block x10;
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    char x30[0x10];
    char x40[0x10];
    char x50[4];
    u8 x54;
} Req;

extern char D_L00_002218D0[];
extern char D_L00_002218D8[];
extern s32 D_0021DC60;

char *func_0011A9EC(void *, void *);
u32 func_0011AB04(const char *);
s32 func_0011D920(char *, const char *, ...);
s32 func_0012E370(void);
long func_0012FEB0(s32, long);
s32 func_01E9E270(s32, s32, s32, s32, s32, void *);
s32 func_0015B568(void);
void func_0015A080(void);
s32 func_L00_00779A28(Ctx *c, s32 a);

/* Sends the player's session details and waits for the reply, giving up on an error or a timeout.
   Returns 1 on success, 0 otherwise. */
s32 func_L00_00773848(u8 *st, s32 arg1, s32 arg2) {
    Req r;
    Ctx *c = D_002234A4;
    s32 ok = 1;

    r.x4 = *c->x34;
    r.x0 = D_001721E0.x14;
    r.x2A = r.x28 = D_001721E0.x2C;
    r.x2E = r.x2C = D_001721E0.x30;
    r.xC = arg1;
    r.x8 = arg2;
    func_0011A9EC(r.x30, D_001721E0.xFE);
    func_0011A9EC(r.x50, D_001721E0.x144);
    r.x54 = 0;
    if (func_0011AB04(D_001721E0.xFE) < 10) {
        func_0011D920(r.x40, D_L00_002218D0, D_001721E0.xFE, 2);
    } else {
        func_0011D920(r.x40, D_L00_002218D8, D_001721E0.xFE, 2);
    }
    r.x10 = *(Block *)D_001721E0.x164;
    D_001721E0.x634 = 1;
    if (D_001721E0.x258 == 0) {
        func_01E9E270(D_001721E0.x7F8 | 0x50, D_001721E0.x8, -1, D_0021DC60, 0x58, &r);
    }
    c->x0 = 1;
    c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
    while (D_001721E0.x634 != 0) {
        if (func_0015B568() != 0 || D_001721E0.x2C4 != 0) {
            c->x10 = 0x30;
            if (c->x14 == 0) {
                c->x14 = 0x30;
            }
            ok = 0;
            break;
        } else {
            c->x1C = 1;
            func_0015A080();
            c->x1C = 0;
            if (func_L00_00779A28(c, 1) == 0) {
                ok = 0;
                break;
            }
        }
    }
    c->x0 = 0;
    D_001721E0.x634 = 0;
    return ok;
}
