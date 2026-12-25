#include "common.h"

typedef struct Name24 {
    char s[0x18];
} Name24;

typedef struct State {
    u8 _p0[0x8];
    s32 x8;
    u8 _pC[0x14 - 0xC];
    s32 x14;
    u8 _p18[0x2C - 0x18];
    u16 x2C;
    u8 _p2E[0x30 - 0x2E];
    u16 x30;
    u8 _p32[0xFE - 0x32];
    char xFE[0x144 - 0xFE];
    char x144[0x164 - 0x144];
    Name24 x164;
    u8 _p17C[0x258 - 0x17C];
    s32 x258;
    u8 _p25C[0x2C4 - 0x25C];
    s32 x2C4;
    u8 _p2C8[0x634 - 0x2C8];
    u8 x634;
    u8 _p635[0x7F8 - 0x635];
    u8 x7F8;
} State;

typedef struct Ctx {
    u8 x0;
    u8 _p1[7];
    s32 x8;
    u8 _pC[4];
    s32 x10;
    s32 x14;
    u8 _p18[4];
    u8 x1C;
    u8 _p1D[0x34 - 0x1D];
    s32 *x34;
} Ctx;

typedef struct Request {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    Name24 x10;
    s16 x28;
    s16 x2A;
    s16 x2C;
    s16 x2E;
    char x30[0x10];
    char x40[0x10];
    char x50[0x10];
} Request;

extern State D_00172160;
extern Ctx *D_002233A4;
extern s32 D_0021DBE0;
extern char D_00221810[];
extern char D_00221818[];

extern char *func_0011A9EC(char *, char *);
extern u32 func_0011AB04(char *);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);
extern s64 func_0012E370(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 func_0015B558(void);
extern void func_0015A050(void);
extern s32 func_L00_00774650(Ctx *, s32);

/* Notes an error; the first one is kept. */
static __inline__ void set_error(Ctx *c, s32 error) {
    c->x10 = error;
    if (c->x14 == 0) {
        c->x14 = error;
    }
}

/* Sends the player's name record with two values and waits for the reply. Returns 0 when the connection is lost or the wait times
 * out, else 1. */
s32 func_L00_0076E838(s32 a0, s32 first, s32 second) {
    Request r;
    Ctx *c;
    State *st;
    Name24 *name;
    s32 ok;

    ok = 1;
    c = D_002233A4;
    r.x4 = *c->x34;
    r.x0 = D_00172160.x14;
    r.x28 = D_00172160.x2C;
    r.x2C = D_00172160.x30;
    r.x2A = D_00172160.x2C;
    r.x2E = D_00172160.x30;
    r.xC = first;
    r.x8 = second;
    func_0011A9EC(r.x30, D_00172160.xFE);
    func_0011A9EC(r.x50, D_00172160.x144);
    r.x50[4] = 0;
    if (func_0011AB04(D_00172160.xFE) < 10) {
        func_0011D920(r.x40, D_00221810, D_00172160.xFE, 2);
    } else {
        func_0011D920(r.x40, D_00221818, D_00172160.xFE, 2);
    }
    name = &D_00172160.x164;
    r.x10 = *name;
    st = &D_00172160;
    st->x634 = 1;
    if (st->x258 == 0) {
        func_01E9E270(st->x7F8 | 0x50, st->x8, -1, D_0021DBE0, 0x58, &r);
    }
    c->x0 = 1;
    c->x8 = func_0012FEB0(func_0012E370(), 0x24000);
    while (st->x634 != 0) {
        if (func_0015B558() != 0) {
            set_error(c, 0x30);
            ok = 0;
            break;
        }
        if (st->x2C4 != 0) {
            set_error(c, 0x30);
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
    D_00172160.x634 = 0;
    return ok;
}
