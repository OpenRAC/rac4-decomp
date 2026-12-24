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
} Req;

extern u16 D_002217D0[];
extern u8 D_00172160[];
extern struct Ctx *D_002233A4;
extern u8 D_0015CC50[];

char *func_0011A9EC(char *, char *);
s32 func_0012E370(void);
long func_0012FEB0(s32, long);
s32 func_01ED7198(void *, void *, s32);
void func_0015B548(s32);
s32 func_0015B558(void);
void func_0015A050(void);
s32 func_L00_00774650(Ctx *c, s32 a);
s32 func_L00_00766DD0(u8 *st);
s32 func_L00_007665A0(u8 *st);

/* Sends a request by name and waits for its answer, noting error 0x12 when the connection fails; then runs the two steps
 * that follow. Returns whether all of it worked. */
s32 func_L00_00766A78(u8 *arg0, s32 arg1) {
    Req r;
    Ctx *c;
    u8 *g;
    s32 ok;
    s32 v;
    char *name;

    c = D_002233A4;
    name = c->x64;
    r.x0 = D_002217D0[0];
    func_0011A9EC(r.x15, name);
    r.x28 = arg1;
    arg0[0x14] = 1;
    c->x0 = 1;
    c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED7198(&r, D_0015CC50, 0));
    g = D_00172160;
    ok = 1;
    while (arg0[0x14] != 0) {
        if (func_0015B558() != 0 || *(s32 *)(g + 0x2C4) != 0) {
            c->x10 = 0x12;
            if (c->x14 == 0) {
                c->x14 = 0x12;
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
    arg0[0x14] = 0;
    if (ok != 0) {
        v = *(s32 *)(arg0 + 0x18);
        if (v == -0x3DD) {
            ok = 0;
        } else if (v == -0x3DC) {
            c->x10 = 0x12;
            if (c->x14 == 0) {
                c->x14 = 0x12;
            }
            ok = 0;
        }
        if (ok != 0) {
            ok = func_L00_00766DD0(arg0);
            if (ok != 0) {
                ok = func_L00_007665A0(arg0);
            }
        }
    }
    return ok;
}
