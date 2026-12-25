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

extern void func_004E29B8(void *, s32);
extern void func_00474368(void *, s32, s32);
extern s32 D_001723F8[];
extern s32 D_002206E8;
/* Hides the turret and its head, records the time of destruction, zeroes its health and enters
   state 7. */
void func_L01_004D4F30(Moby *m) {
    Vars *v;
    Timer *t;

    m->f98 = 0;
    v = m->fAC;
    m->f34 = (m->f34 | 0x41) & 0xEFFF;
    t = &v->t2F0;
    func_004E29B8(m, 1);
    if (v->f348 != 0) {
        v->f348->f34 |= 0x41;
        v->f348->f34 &= 0xEFFF;
        v->f348->f98 = 0;
        func_004E29B8(v->f348, 1);
    }
    t->f4 = 1;
    t->f8 = D_001723F8[0];
    *(s32 *)((u8 *)v + 0x2F0) = D_002206E8;
    *(s32 *)((u8 *)v + 0x50) = 0;
    *(s32 *)((u8 *)v + 0x310) = 0;
    func_00474368(m, 7, -1);
}
