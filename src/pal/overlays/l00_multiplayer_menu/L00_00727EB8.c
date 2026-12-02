#include "common.h"

typedef struct Pair {
    char *a;
    s32 b;
} Pair;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*x28)(VObj *, char *);
    u8 pad2C[0x48 - 0x2C];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    u8 pad58[0x80 - 0x58];
    s32 (*x80)(VObj *, s32, Pair *);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(VObj *, s32);
    u8 padA4[0xE8 - 0xA4];
    void (*xE8)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    VObj *xB4;
    u8 padB8[0xBC - 0xB8];
    VObj *xBC;
    VObj *xC0;
    u8 padC4[0xC8 - 0xC4];
    VObj *xC8[2];
    VObj *xD0;
    u8 padD4[0xD8 - 0xD4];
    VObj *xD8;
    VObj *xDC;
    VObj *xE0;
    VObj *xE4;
    VObj *xE8;
    VObj *xEC;
    u8 padF0[0x100 - 0xF0];
    VObj *x100;
    u8 pad104[0x240 - 0x104];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    u8 x260;
    u8 pad261[0x36C - 0x261];
    s32 x36C;
    s32 x370;
    u8 pad374[0x474 - 0x374];
    s32 x474;
    s32 x478;
} Obj;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

typedef struct {
    u8 pad0[0x3C];
    s32 x3C;
} Glob;

extern State D_00171DB8;
extern u8 D_00220AD0;
extern u8 D_00220AD1;
extern char D_00220F58[];
extern char D_00220F60[];
extern Glob *D_002234A4;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FFC0(s32, f32, f32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_0071F750(Obj *, s32, s32);
extern s32 func_0045E850(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);

void func_L00_00727EB8(Obj *p) {
    Pair arg;
    Pair text;
    char buf[80];
    s32 i;

    func_L00_0071FC90(p, 0x39, 0xFFFFFFFF);
    if (D_00171DB8.xBD == 4) {
        func_L00_0071FFC0(p->x240 | 0x3B, -0.01f, 0.0f);
    }
    p->xC0->x58->xE8(p->xC0, D_002234A4->x3C + 4);
    text.a = D_00220F58;
    text.b = func_0045E850(0x1A5A);
    arg = text;
    p->xBC->x58->x80(p->xBC, 2, &arg);
    p->xBC->x58->x20(p->xBC, 3, 0);
    p->xBC->x58->xA0(p->xBC, 1);
    p->xBC->x58->x54(p->xBC, 0);
    p->xD8->x58->x20(p->xD8, 4, 0);
    p->xDC->x58->x20(p->xDC, 3, 0);
    p->xE0->x58->x20(p->xE0, 4, 0);
    p->xE4->x58->x20(p->xE4, 4, 0);
    p->xE8->x58->x20(p->xE8, 2, 0);
    p->xEC->x58->x20(p->xEC, 2, 0);
    if (D_00171DB8.xBD == 5) {
        f32 s = 0.8f;
        p->x100->x58->x48(p->x100, s, s);
    } else if (D_00171DB8.xBD == 3) {
        f32 s = 0.9f;
        p->x100->x58->x48(p->x100, s, s);
    }
    for (i = 0; i < 4; i++) {
        p->xC8[i]->x58->x20(p->xC8[i], 2, 0);
        p->xC8[i]->x58->x54(p->xC8[i], 0);
    }
    func_0011D920(buf, D_00220F60, func_0045E850(0x1334), func_0045E850(0x1335));
    p->xC8[1]->x58->x28(p->xC8[1], buf);
    func_0011D920(buf, D_00220F60, func_0045E850(0x1336), func_0045E850(0x1337));
    p->xD0->x58->x28(p->xD0, buf);
    func_L00_0071FD20(p, 4, 1, 0x35, 0x36);
    func_L00_0071FD20(p, 5, 2, 3, 0xFFFFFFFF);
    func_L00_0071F230(p);
    func_L00_0071F750(p, 0xA, 0);
    p->x474 = -1;
    p->x478 = -1;
    p->x36C = 0xA;
    {
        s32 one = 1;
        p->x260 = one;
    }
    p->x370 = 0;
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DF20(p->xB4);
    func_L00_0070DEB0(p->xB0);
}
