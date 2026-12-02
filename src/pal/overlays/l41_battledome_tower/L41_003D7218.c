#include "common.h"

typedef struct {
    f32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
    f32 f30;
    s32 f34;
    s32 f38;
} State;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(void *, s32, s32, s32, s32);
} Vt;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
} Info;

typedef struct {
    u8 pad0[4];
    Info *f4;
} Info2;

typedef struct {
    u8 pad0[0x14];
    Vt *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x2F10 - 0x266E];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2F28 - 0x2F18];
    Info2 *f2F28;
    u8 pad2F2C[0x31F0 - 0x2F2C];
} Player;

extern void func_0053DED0(s32 *, void *, s32);
extern void func_00474368(u8 *, s32, s32);
extern void func_L01_004D2950(u8 *, s32);
extern s32 func_00512370(u8 *);
extern void func_L41_00629FE8(s32, s32, s32);
extern void func_L00_005CABB0(s32, s32, s32, s32);
extern Player *D_00344C38[];
extern s32 D_0021E714;
extern s32 *D_0021DE2C;
extern Player D_00347AA0[];

void func_L41_003D7218(u8 *arg0, s32 *arg1) {
    u8 flag;
    s32 id;
    s32 time;
    f32 f;
    s32 a10;
    s32 a14;
    s32 a18;
    s32 a1C;
    State *s;
    u32 kind;
    s32 ok;
    Player *pl;
    Player *pl0;
    Player *p;
    Player *q;
    s32 i;

    kind = *arg1 & 0xF;
    s = *(State **)(arg0 + 0xAC);
    switch (kind) {
    case 1:
        func_0053DED0(arg1, &id, 4);
        func_0053DED0(arg1, &time, 4);
        if (id == -1) {
            if (time > s->f14) {
                s->f14 = time;
                func_L01_004D2950(arg0, 0);
            }
            break;
        }
        ok = 0;
        if (s->f10 == -1) {
            ok = 1;
        } else if (s->f10 != id) {
            if (time > s->f14) {
                ok = 1;
            } else if (time == s->f14) {
                if (id < s->f10) ok = 1; else ok = 0;
            }
            if (ok) {
                func_L01_004D2950(arg0, 0);
            }
        }
        pl = D_00344C38[id];
        if (ok && pl != NULL) {
            s->f14 = time;
            s->f2C = 0;
            s->f10 = pl->f2F10;
            pl->f14->f3C(pl, 0x37, 1, 1, 1);
            arg0[0x30] = 0xFF;
            if (s->f34 == 0) {
                func_00474368(arg0, 3, -1);
                if (pl->f2F28->f4->f40 == 0) {
                    func_00474368(arg0, 4, -1);
                }
            } else {
                func_00474368(arg0, 3, -1);
            }
            s->f38 = 0;
            *(f32 *)((u8 *)s + 0x30) = s->f0 * (s->f28 * 6.2831855f);
            if (D_0021E714 == 1) {
                p = D_00347AA0;
                i = 0;
                if (i < *D_0021DE2C) {
                    q = p;
                    do {
                        s32 t;
                        t = p->f2F14;
                        if (pl->f2F14 != t && t == s->f4) {
                            func_L00_005CABB0(0x299D, 0x314, 3000, 2);
                        }
                        q++;
                        i++;
                        p = q;
                    } while (i < *D_0021DE2C);
                }
            }
        } else {
            arg0[0x30] = 0x20;
        }
        break;
    case 0:
        func_0053DED0(arg1, &f, 4);
        func_0053DED0(arg1, &a10, 4);
        func_0053DED0(arg1, &a14, 4);
        func_0053DED0(arg1, &flag, 1);
        func_0053DED0(arg1, &a18, 4);
        func_0053DED0(arg1, &a1C, 4);
        if (flag) {
            func_L01_004D2950(arg0, 0);
        }
        if (s->f18 < (s32)(arg1[1] + ((u32)arg1[0] >> 14))) {
            pl0 = NULL;
            if (s->f10 >= 0) {
                pl0 = D_00344C38[s->f10];
            }
            if (a10 != 0 || pl0 == NULL || pl0->f266D == 0) {
                s->f0 = f;
                s->f4 = a18;
                s->f8 = a1C;
            }
            s->f18 = arg1[1] + ((u32)arg1[0] >> 14);
            s->f24 = f;
            if (s->f0 == -1.0f || s->f0 == 1.0f) {
                s->f20 = a14;
                arg0[0x67] = 1;
                if (D_0021E714 == 1) {
                    func_L41_00629FE8(func_00512370(arg0), arg1[1], a1C);
                }
            }
            if (s->f34 != 0 && a10 != 0) {
                if (s->f0 == 1.0f) {
                    func_00474368(arg0, 5, -1);
                } else if (arg0[0x20] == 5) {
                    func_00474368(arg0, 1, -1);
                }
            }
        }
        break;
    }
}
