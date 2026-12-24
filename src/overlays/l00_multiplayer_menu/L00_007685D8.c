#include "common.h"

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
    char x2C[0xC8];
} Req;

extern u8 D_0015D088[];
extern void *D_002233A4;
extern u16 D_002217E0[];
extern u8 D_00172160[];
extern void func_0011A9EC(void *, void *);
extern void func_L00_005C1758(char *dst, char *src, s32 n);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_01ED4E98(void *, void *, s32);
extern void func_0015A050(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern s32 func_L00_00774650(void *, s32);
extern s32 func_L00_00769DE0(void *);

/* Sends the request with the message copy and waits for it, then finishes on success. */
s32 func_L00_007685D8(u8 *arg0, s32 arg1, char *arg2) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;
    char *name;

    c = D_002233A4;
    name = c->x64;
    r.x0 = D_002217E0[0];
    func_0011A9EC(r.x15, name);
    r.x28 = arg1;
    func_L00_005C1758(r.x2C, arg2, 0xC8);
    arg0[0x80] = 1;
    c->x0 = 1;
    c->x8 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED4E98(&r, D_0015D088, 0));
    g = D_00172160;
    ok = 1;
    while (arg0[0x80] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x1E;
            if (c->x14 == 0) {
                c->x14 = 0x1E;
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
    arg0[0x80] = 0;
    if (ok != 0) {
        v = *(s32 *)(arg0 + 0x84);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x1E;
        } else {
            goto skip;
        }
        c->x10 = v;
        if (c->x14 == 0) {
            c->x14 = v;
        }
        ok = 0;
    skip:
        if (ok != 0 && arg0[0x408] != 0 && arg0[0x410] == 0) {
            ok = func_L00_00769DE0(arg0);
        }
    }
    return ok;
}
