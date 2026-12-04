#include "common.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    void *(*x4C)(Player *);
} PVt;

typedef struct {
    u8 pad0[0x23];
    u8 x23;
    u8 pad24[0x34 - 0x24];
    u16 x34;
    u16 x36;
} Moby;

typedef struct {
    u8 pad0[0x44];
    f32 x44;
} Cam;

typedef struct {
    u8 pad0[4];
    Cam *x4;
} CamRef;

typedef struct {
    u8 pad0[0x3C];
    u8 x3C;
} Anim;

typedef struct {
    u8 pad0[9];
    s8 x9;
    u8 padA[0x1F - 0xA];
    s8 x1F;
    u8 pad20;
    s8 x21;
    u8 pad22[0x2A - 0x22];
    u8 x2A;
    u8 pad2B[0x32 - 0x2B];
    u8 x32;
} Game;

struct Player {
    u8 pad0[0x14];
    PVt *x14;
    u8 pad18[0x100 - 0x18];
    s32 x100;
    s32 x104;
    f32 x108;
    u8 pad10C[0x408 - 0x10C];
    s16 x408;
    s16 x40A;
    u8 pad40C[0x414 - 0x40C];
    s16 x414;
    s16 x416;
    u8 pad418[0x422 - 0x418];
    s16 x422;
    u8 pad424[0x2662 - 0x424];
    u8 x2662;
    u8 pad2663[0x266D - 0x2663];
    u8 x266D;
    u8 x266E;
    u8 pad266F[0x26E0 - 0x266F];
    s32 x26E0;
    void *x26E4;
    u8 pad26E8[0x2DF0 - 0x26E8];
    s32 x2DF0;
    u8 pad2DF4[0x2E20 - 0x2DF4];
    f32 x2E20;
    u8 pad2E24[0x2E34 - 0x2E24];
    s16 x2E34;
    u8 pad2E36[0x2ED5 - 0x2E36];
    s8 x2ED5;
    u8 pad2ED6[0x2EF0 - 0x2ED6];
    Moby *x2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 x2F10;
    s32 x2F14;
    u8 pad2F18[0x2F24 - 0x2F18];
    f32 x2F24;
    CamRef *x2F28;
    u8 pad2F2C[0x2F70 - 0x2F2C];
    u8 x2F70[0x10];
    u8 x2F80[0x10];
    u8 pad2F90[0x2FB0 - 0x2F90];
    f32 x2FB0;
    s32 x2FB4;
    u8 pad2FB8[0x2FC0 - 0x2FB8];
    f32 x2FC0;
};

extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern Game *D_0021E078;
extern u8 *D_L00_0021E070;

extern void func_0051B910(Player *);
extern Anim *func_00476F70(Moby *);
extern u8 *func_0046BDA0(Player *);
extern void func_00520F80(Player *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void func_00540AB0(Player *);
extern void func_00520E68(Player *, s32, s32);
extern void func_00477A40(Moby *, s32);
extern void func_0051B7B8(Player *);
extern void func_005270D8(Player *, s32);
extern s32 func_00527028(Player *);
extern void func_0054A360(void *, s32, s32, s32, s32);
extern s32 func_00523A60(Player *, s32);
extern void func_004A8A28(void *, s32, s32);
extern void func_00546F00(Player *, u8 *, u8 *, s32);
extern s32 func_00497A90(void *);
extern void func_00497A70(void *);

static inline void reset_state(Player *p) {
    p->x2662 = 0;
    p->x2EF0->x34 &= 0x7FFF;
    p->x266E = 0;
    func_0051B910(p);
}

void func_0051B270(Player *p) {
    u8 b[0x10];
    u8 a[0x10];
    Anim *an;
    CamRef *cr;
    Cam *c;
    u8 *r;
    s32 id;

    if (D_0021EE54 == 0) {
        f32 f;
        p->x2662 = 0;
        p->x2ED5 = -1;
        p->x2EF0->x34 &= 0x7FFF;
        p->x266E = 0;
        func_0051B910(p);
        f = p->x2F24;
        cr = p->x2F28;
        p->x2DF0 = 0;
        p->x2E20 = f;
        if (cr != 0 && (c = cr->x4) != 0) {
            if (p->x266D != 0) {
                c->x44 = f;
            } else if (c->x44 == 0.0f) {
                c->x44 = f;
            }
        }
        an = func_00476F70(p->x2EF0);
        if (an != 0) {
            an->x3C = 1;
        }
        if (p->x266D == 0) {
            goto tail;
        }
        if (D_0021EE54 == 0 && D_0021EE58 == 1) {
            r = func_0046BDA0(p);
            if (r != 0) {
                func_00520F80(p, r, r + 0x10, 0, 1, 1, 1, 1);
            } else {
                func_00520F80(p, p->x2F70, p->x2F80, 0, 1, 1, 1, 1);
            }
            func_00540AB0(p);
        } else {
            func_00520F80(p, p->x2F70, p->x2F80, 0, 1, 1, 1, 1);
        }
        p->x100 = 0;
        p->x104 = 0;
        p->x2E34 = 1;
        p->x108 = 1.0f;
        func_00520E68(p, 0x1A, 0x10);
        goto tail;
    }
    p->x414 = 0;
    if ((f32)p->x416 > 0.0f) {
        p->x2FC0 = 1.0f;
        func_00477A40(p->x2EF0, 0);
    }
    p->x416 = 0;
    p->x408 = 0;
    p->x2FB4 = 0;
    p->x40A = 0;
    p->x2ED5 = -1;
    p->x2FB0 = 1.0f;
    func_0051B7B8(p);
    if (D_0021E078->x21 != 0) {
        func_005270D8(p, 3);
    } else {
        id = func_00527028(p);
        func_0054A360(p->x26E4, id, 0, 0, 0);
        func_00523A60(p, id);
        if (p->x266D != 0) {
            func_004A8A28(p->x14->x4C(p), id, -1);
        }
        if (D_0021EE54 != 1 || (D_0021E078->x9 != 0 && D_0021E078->x2A == D_0021EE54)) {
            func_0054A360(p->x26E4, 0xD, 0, 0, 0);
            if (p->x266D != 0) {
                func_004A8A28(p->x14->x4C(p), 0xD, -1);
            }
        }
    }
    if (D_0021E078->x1F != 0) {
        func_0054A360(p->x26E4, 0x11, 0, 0, 0);
    }
    func_0054A360(p->x26E4, 0x12, 0, 0, 0);
    func_0054A360(p->x26E4, 0xE, 0, 0, 0);
    reset_state(p);
    *(s32 *)((u8 *)p + 0x2DF0) = 0;
    *(f32 *)((u8 *)p + 0x2E20) = 50.0f;
    if (D_0021EE54 == 1) {
        p->x422 = 100;
    }
    cr = p->x2F28;
    if (cr != 0 && (c = cr->x4) != 0) {
        if (p->x266D != 0 || c->x44 == 0.0f) {
            c->x44 = p->x2E20;
        }
    }
    p->x26E0 = 0;
    an = func_00476F70(p->x2EF0);
    if (an != 0) {
        an->x3C = 1;
    }
    func_00546F00(p, a, b, 0);
    if (p->x266D == 0) {
        goto tail;
    }
    func_00520E68(p, 0x1A, 0x10);
    func_00520F80(p, a, b, 0, 1, 1, 1, 1);
    *(s16 *)((u8 *)p + 0x2E34) = 1;
    *(f32 *)((u8 *)p + 0x108) = 2.0f;
    *(s32 *)((u8 *)p + 0x100) = 0;
    *(s32 *)((u8 *)p + 0x104) = 0;
    if (D_0021EE54 != 1) {
        return;
    }
    if (func_00497A90(p->x14->x4C(p)) != 0) {
        func_00497A70(p->x14->x4C(p));
    }
tail:
    if (D_0021EE54 == 1 && D_0021E078->x32 != 0) {
        (D_L00_0021E070 + p->x2F10)[0xFA] = 0;
        p->x2F24 = 50.0f;
        p->x2FB0 = 1.0f;
        p->x2F14 = 0;
        p->x40A = 0;
        p->x2EF0->x23 = 0x80;
        p->x2EF0->x34 &= 0xDFFF;
        p->x2EF0->x36 &= 0xFFF7;
    }
}
