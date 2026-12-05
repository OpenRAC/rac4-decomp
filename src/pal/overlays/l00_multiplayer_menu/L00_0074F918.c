#include "common.h"

typedef struct Pair {
    s32 a;
    s32 b;
} Pair;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    s32 (*x20)(VObj *, s32, s32);
    u8 pad24[0x54 - 0x24];
    void (*x54)(VObj *, s32);
    u8 pad58[0x80 - 0x58];
    s32 (*x80)(VObj *, s32, Pair *);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(VObj *, s32);
    u8 padA4[0xD4 - 0xA4];
    void (*xD4)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB0 - 0xA4];
    VObj *xB0;
    VObj *xB4;
    VObj *xB8;
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    VObj *xD4;
    VObj *xD8;
    VObj *xDC;
    VObj *xE0;
    VObj *xE4;
    VObj *xE8;
    VObj *xEC;
    VObj *xF0;
    u8 padF4[0x240 - 0xF4];
    s32 x240;
    u8 pad244[0x26C - 0x244];
    s32 x26C;
    s32 x270;
    u8 pad274[0x6E0 - 0x274];
    s32 x6E0;
    u8 pad6E4[0x2AE8 - 0x6E4];
    u8 x2AE8;
} Obj;

typedef struct Cfg {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0x167E - 0x38];
    u8 x167E;
} Cfg;

typedef struct {
    u8 pad0[0x60];
    s32 x60;
} Glob;

extern Cfg D_001721E0;
extern Glob *D_00220DD4;
extern u8 D_00220AD1;
extern u8 D_00220AD0;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern s32 func_00506000(s32, s32);
extern void func_L00_0071F230(Obj *);
extern s32 func_0045E850(s32);
extern void func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);

void func_L00_0074F918(Obj *p) {
    Pair arg;
    Pair text;

    func_L00_0071FC90(p, 0x27, 0xFFFFFFFF);
    p->xB8->x58->x20(p->xB8, 4, 0);
    p->xBC->x58->x20(p->xBC, 4, 0);
    p->xC0->x58->x20(p->xC0, 4, 0);
    p->xC4->x58->x20(p->xC4, 4, 0);
    p->xC8->x58->x20(p->xC8, 4, 0);
    p->xCC->x58->x20(p->xCC, 4, 0);
    if (D_001721E0.x167E) {
        p->xD0->x58->x20(p->xD0, 4, 0);
    } else {
        p->xD0->x58->x20(p->xD0, 1, 0);
    }
    func_00506000(p->x240 | 0x37, 0);
    func_00506000(p->x240 | 7, 0);
    func_00506000(p->x240 | 8, 0);
    func_00506000(p->x240 | 6, 0);
    p->xDC->x58->x20(p->xDC, 2, 0);
    text.a = func_0045E850(0x342D);
    text.b = func_0045E850(0x342E);
    arg = text;
    p->xE0->x58->x80(p->xE0, 2, &arg);
    p->xE0->x58->x20(p->xE0, 3, 0);
    p->xE0->x58->xA0(p->xE0, 1);
    p->xE0->x58->x54(p->xE0, 0);
    p->xE4->x58->x20(p->xE4, 2, 0);
    p->xE8->x58->x20(p->xE8, 2, 0);
    p->xEC->x58->x20(p->xEC, 2, 0);
    p->xF0->x58->x20(p->xF0, 2, 0);
    p->xD8->x58->x20(p->xD8, 2, 0);
    p->xD8->x58->x54(p->xD8, 0);
    p->xD4->x58->xD4(p->xD4, D_00220DD4->x60);
    func_L00_0071FD20(p, 0x41, 1, 0x23, 0x24);
    func_L00_0071FD20(p, 0x37, 2, 0x15, 0xFFFFFFFF);
    func_L00_0071FD20(p, 0x42, 3, 0x10, 0xFFFFFFFF);
    func_L00_0071F230(p);
    p->x26C = 0;
    p->x270 = 2;
    p->x2AE8 = D_001721E0.x34 > 0;
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DEB0(p->xB0);
    func_L00_0070DF20(p->xB4);
    p->x6E0 = -1;
    p->xA0 = 0x1F;
}
