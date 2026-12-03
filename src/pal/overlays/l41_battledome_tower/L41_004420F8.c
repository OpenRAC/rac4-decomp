#include "common.h"

typedef struct {
    f32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x2C - 0x14];
    f32 f2C;
    s32 f30;
    u8 pad34[0x3C - 0x34];
    f32 f3C;
} State;

typedef struct {
    u8 pad0[0x2F14];
    s32 f2F14;
    u8 pad2F18[0x31F0 - 0x2F18];
} Player;

typedef struct {
    f32 dt;
    s32 team;
    s32 id;
} Msg0;

extern void func_0053DED0(s32 *, void *, s32);
extern void func_004E2EF0(s32, s32, u8 *);
extern s32 func_00512370(u8 *);
extern void func_L41_00629FE8(s32, s32, s32);
extern s32 func_L00_005CABB0(s16, s16, u32, s32);
extern s32 D_0021E714;
extern s32 *D_0021DE2C;
extern Player D_00347AA0[];

static inline s32 team_of(Player *pl) {
    return pl->f2F14;
}

void func_L41_004420F8(u8 *arg0, s32 *arg1) {
    f32 dt;
    s32 team;
    s32 id;
    f32 f;
    s32 a;
    s32 b;
    State *s;
    u32 kind;
    s32 i;
    Player *p;
    Player *q;

    kind = *arg1 & 0xF;
    s = *(State **)(arg0 + 0xAC);
    switch (kind) {
    case 0:
        id = -1;
        dt = 0.0f;
        team = 10;
        func_0053DED0(arg1, &dt, 4);
        func_0053DED0(arg1, &team, 4);
        func_0053DED0(arg1, &id, 4);
        s->f3C += dt;
        s->f2C += 1.0f;
        if (arg0[0x67] != 1) {
            if (s->f4 == 10) {
                s->f8 = team;
            } else if (team != s->f4) {
                s->f8 = team;
            }
        }
        *(s32 *)((u8 *)s + 0x10) = id;
        if (D_0021E714 == 1) {
            p = D_00347AA0;
            i = 0;
            if (i < *D_0021DE2C) {
                q = p;
                do {
                    s32 t;
                    t = p->f2F14;
                    if (team != t && t == s->f4) {
                        func_L00_005CABB0(0x299D, 0x314, 3000, 2);
                    }
                    q++;
                    i++;
                    p = q;
                } while (i < *D_0021DE2C);
            }
        }
        break;
    case 1:
        f = s->f0;
        func_0053DED0(arg1, &f, 4);
        s->f0 = f;
        break;
    case 2:
        kind = s->f8;
        a = kind;
        b = *(s32 *)((u8 *)s + 0x10);
        func_0053DED0(arg1, &a, 4);
        func_0053DED0(arg1, &b, 4);
        s->f4 = a;
        s->f8 = a;
        s->f10 = b;
        s->f30 = -1;
        arg0[0x67] = 1;
        func_004E2EF0(3, 0, arg0);
        func_L41_00629FE8(func_00512370(arg0), arg1[1], a);
        break;
    }
}

