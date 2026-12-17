#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Cls;

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
} Sub;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x298];
    Timer t2F0;
    u8 pad2FC[0x14];
    s32 f310;
    s32 f314;
    u8 pad318[0x24];
    s32 f33C;
    u8 pad340[8];
    Sub *f348;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[3];
    Cls *f24;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[7];
    u16 f34;
    u8 pad36[0x12];
    f32 f48;
    u8 pad4C[0x4C];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[0xC];
    u16 fBC;
} Moby;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Game;

extern void func_L01_00626818(void *, s32);
extern s32 func_L01_004D2B58(s32);
extern void func_L01_004D2B68(s32);
extern void func_L01_004D2B78(Moby *);
extern void func_L01_00591940(void *, s32, f32);
extern void func_L01_00591BD8(void *, s32, s32);
extern Game D_172160;
extern s32 D_00220630;
extern s32 D_0021DDB8;
extern s32 D_00222D14;

void func_L01_004D2D00(Moby *m) {
    Cls *c;
    Vars *v;
    Timer *t;

    c = m->f24;
    v = m->fAC;
    m->f34 &= 0xFFBE;
    m->f34 |= c->f44 & 0x1000;
    m->f98 = c->f10;
    t = &v->t2F0;
    if (v->f348 != 0) {
        v->f348->f34 |= 0x41;
        v->f348->f34 &= 0xEFFF;
        v->f348->f98 = 0;
        func_L01_00626818(v->f348, 1);
    }
    m->f2C = 0xFF;
    t->f4 = 0;
    t->f8 = D_172160.f218;
    *(s32 *)((u8 *)v + 0x2F0) = D_00220630;
    *(s32 *)((u8 *)v + 0x310) = 0;
    *(f32 *)((u8 *)v + 0x50) = *(s32 *)((u8 *)v + 0x54);
    *(s32 *)((u8 *)v + 0x314) = D_0021DDB8 + 0x3C;
    if (v->f33C >= 0 && func_L01_004D2B58(D_00222D14 + (v->f33C << 8)) == 0) {
        func_L01_004D2B68(D_00222D14 + (v->f33C << 8));
    }
    func_L01_00591940(m, 0, 0.0f);
    m->f48 = 1.0f;
    if (m->f20 != 0) {
        func_L01_00591BD8(m, 1, -1);
    }
    if (m->fBC == 0x2555 || m->fBC == 0x2556) {
        func_L01_004D2B78(m);
    }
}
