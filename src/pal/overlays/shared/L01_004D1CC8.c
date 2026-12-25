#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Cls;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x200 - 0x58];
    s32 f200;
    u8 pad204[8];
    s32 f20C;
    s32 f210;
    s32 f214;
    f32 f218;
    s32 f21C;
    u8 pad220[8];
    f32 f228;
    f32 f22C;
    f32 f230;
    s32 f234;
    s32 f238;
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
    s16 fBC;
    u8 padBE[0x32];
    u128 fF0;
} Moby;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Game;

extern Game D_001721E0;
extern const s32 D_002204B0;
extern s32 D_0021DE40;
extern void func_004740D0(void *, s32, f32);
extern void func_00474368(void *, s32, s32);

/* Resets the object for a new life: flags, timer, colour and speed values, then its first animation. */
void func_L01_004D1CC8(Moby *m) {
    Cls *c = m->f24;
    Vars *v = m->fAC;
    Timer *t;

    m->f34 &= 0xFFBE;
    m->f34 |= c->f44 & 0x1000;
    m->f98 = c->f10;
    t = (Timer *)&v->f200;
    m->f2C = 0xFF;
    t->f4 = 0;
    t->f8 = D_001721E0.f218;
    *(s32 *)((u8 *)v + 0x200) = D_002204B0;
    *(s32 *)((u8 *)v + 0x20C) = 0;
    *(f32 *)((u8 *)v + 0x50) = v->f54;
    v->f210 = D_0021DE40 + 0x32;
    v->f22C = 0.0f;
    v->f214 = 0;
    v->f230 = 1.0f;
    v->f218 = 15.0f;
    v->f234 = 540;
    v->f238 = 90;
    v->f21C = -2;
    func_004740D0(m, 0, v->f22C);
    m->f48 = 1.0f;
    if (m->f20 != 0) {
        func_00474368(m, 1, -1);
    }
    if (m->fBC == 0x2557) {
        m->fF0 = 0;
        *(f32 *)((u8 *)m + 0xF8) = v->f228;
    }
}
