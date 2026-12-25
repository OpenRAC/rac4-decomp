#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x70];
    u8 *x70;
    u8 pad74[0x94 - 0x74];
    s32 x94;
} Obj;

typedef struct {
    u8 pad0[0x70];
    u8 *x70;
    u8 pad74[0xB0 - 0x74];
} Ent;

typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
    u8 pad18[4];
    f32 x1C;
    f32 x20;
    f32 x24;
} SC;

typedef struct {
    u8 pad0[0x2C];
    f32 x2C;
    f32 x30;
    u8 pad34[8];
    s16 x3C;
    s16 x3E;
    f32 x40;
    f32 x44;
    f32 x48;
    f32 x4C;
    f32 x50;
    f32 x54;
    f32 x58;
} S0;

typedef struct {
    u8 pad0[0xD0];
    f32 xD0;
    f32 xD4;
    f32 xD8;
    f32 xDC;
    u8 padE0[0xF9 - 0xE0];
    u8 xF9;
    s16 xFA;
    u8 padFC[0x104 - 0xFC];
    f32 x104;
    f32 x108;
    s16 x10C;
} S1;

typedef struct {
    u8 pad0[2];
    s16 x2;
    u8 pad4[0x1C - 4];
    f32 x1C;
    f32 x20;
    u8 pad24[4];
    f32 x28;
    f32 x2C;
    f32 x30;
    f32 x34;
    f32 x38;
} SR;

typedef struct {
    u8 pad0[0x3C];
    f32 x3C;
    f32 x40;
    f32 x44;
    s32 x48;
    u8 pad4C[2];
    s16 x4E;
} ST;

typedef struct {
    u8 pad0[6];
    s16 x6;
    u8 pad8[4];
    f32 xC;
} SU;

extern f32 D_0021E350;
extern Ent D_0022E110[];
extern s32 D_002221F8;
f32 D_0022206C = 0;
f32 D_00222070 = 0;
f32 D_00222074 = 0;
s32 D_00222078 = 0;

extern f32 camera_spring_value(f32 *v, f32 cur, f32 target, f32 k, f32 damp, f32 limit);
extern f32 func_00475AD0(f32 *, f32 *, f32, f32, f32, f32);
extern void func_L00_0058EB10(s32, f32, f32);

void func_L00_0058B868(Obj *p)
{
    SC *c;
    S0 *s0;
    S1 *s1;
    S0 *o0;
    S1 *o1;
    SR *r;
    ST *t;
    SU *u;
    u8 *b;
    u8 *ob;
    f32 tgt;

    c = (SC *)(p->x70 + 0x1E0);
    c->x14 = (&D_0021E350)[p->x94];
    c->x1C = 0.0f;
    c->x20 = 0.0f;
    c->x10 = 0.0f;
    c->x24 = 0.0f;
    b = p->x70;
    s0 = (S0 *)(b + 0x180);
    s1 = (S1 *)(b + 0x60);
    ob = ((Ent *)(p->x94 * 0xB0 + (u32)D_0022E110))->x70;
    o0 = (S0 *)(ob + 0x180);
    o1 = (S1 *)(ob + 0x60);
    if (s0->x3C != 0) {
        s0->x2C = camera_spring_value(&s0->x44, s0->x2C, s0->x40, s0->x48, 0.2f, c->x1C);
    } else {
        s0->x2C = camera_spring_value(&s0->x44, s0->x2C, o0->x2C, s0->x48, 0.2f, c->x1C);
    }
    if (s0->x3E != 0) {
        s0->x30 = camera_spring_value(&s0->x50, s0->x30, s0->x4C, s0->x54, 0.2f, 0.0f);
    } else {
        s0->x30 = camera_spring_value(&s0->x50, s0->x30, o0->x30, s0->x54, 0.2f, 0.0f);
    }
    if (s1->xFA != 0) {
        s1->xD0 = camera_spring_value(&s1->xDC, s1->xD0, s1->xD4, s1->xD8, 0.2f, 0.0f);
    } else {
        s1->xD0 = camera_spring_value(&s1->xDC, s1->xD0, o1->xD0, s1->xD8, 0.2f, 0.0f);
    }
    s0->x3C = 0;
    s0->x3E = 0;
    *(s32 *)&s0->x40 = 0;
    *(s32 *)&s0->x4C = 0;
    s0->x58 = o0->x2C;
    s1->xFA = 0;
    s1->xD4 = 0.0f;
    *(s16 *)(p->x70 + 0x10) = 1;
    r = (SR *)(p->x70 + 0x20);
    r->x1C = 0.005f;
    r->x20 = 0.2f;
    r->x2 = 0;
    if (r->x2C != 0.0f) {
        func_00475AD0(&r->x28, &r->x30, r->x2C, r->x34, r->x38, 1.0f);
    } else if (r->x28 != 0.0f) {
        func_00475AD0(&r->x28, &r->x30, 0.0f, r->x34, r->x38, 1.0f);
    }
    *(s32 *)&r->x2C = 0;
    func_L00_0058EB10(p->x94, D_0022206C, D_00222074);
    *(f32 *)((u8 *)s1 + 0x104) = D_00222070;
    *(f32 *)((u8 *)s1 + 0x108) = D_00222074;
    *(u8 *)((u8 *)s1 + 0xF9) = 0;
    *(s16 *)((u8 *)s1 + 0x10C) = (D_00222078 * 5 + 2) / 6;
    t = (ST *)(p->x70 + 0x210);
    t->x44 = 0.1f;
    t->x3C = 1.0f;
    t->x40 = 8.0f;
    t->x48 = (&D_002221F8)[p->x94];
    t->x4E = 0;
    u = (SU *)(p->x70 + 0x260);
    u->xC = 6.0f;
    u->x6 = 0;
}
