/* cflags: -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x7C - 0x4C];
    void (*x7C)(VObj *);
    s32 (*x80)(VObj *, s32, s32 *);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(VObj *, s32);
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
    VObj *xF4;
    VObj *xF8;
    VObj *xFC;
    VObj *x100;
    VObj *x104;
    VObj *x108;
    u8 pad10C[0x240 - 0x10C];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    u8 x260[0x6C4 - 0x260];
    u8 x6C4;
    u8 x6C5;
    u8 x6C6;
    u8 pad6C7[0x6D0 - 0x6C7];
    s32 tab[5][0xBE];
    u8 x15A8[0xBE];
} Obj;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

typedef struct {
    u8 pad0[0x14];
    u8 x14;
} Sub;

typedef struct {
    u8 pad0[0x44];
    Sub *x44;
} Glob;

extern State D_00171DB8;
extern u8 D_00220AD0;
extern u8 D_00220AD1;
extern Glob *D_002234A4;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_0071F750(Obj *, s32, s32);
extern s32 func_0045E850(s32);
extern void func_L00_00710A60(void *, s32, s32, s32);
extern void func_L00_00710CD8(void *);
extern void func_L00_0073A410(Obj *);
extern s32 func_00506000(s32, s32);
extern void func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);

void func_L00_00738F38(Obj *p) {
    s32 lbl;
    s32 i;
    s32 v;
    s32 t;

    func_L00_0071FC90(p, 0x37, 0xFFFFFFFF);
    func_L00_0071FD20(p, 0x21, 1, 0x33, 0x34);
    func_L00_0071FD20(p, 0x22, 2, 0x23, 0xFFFFFFFF);
    func_L00_0071F230(p);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xEC->x58->x20(p->xEC, 1, 0);
    v = D_00171DB8.xBD;
    if (v == 3) {
        f32 s = 0.9f;
        p->x104->x58->x48(p->x104, s, s);
        s = 0.8f;
        p->x108->x58->x48(p->x108, s, s);
    } else if (t = v - 4, (u8)t < 2) {
        f32 s = 0.8f;
        p->xF8->x58->x48(p->xF8, s, s);
        p->xFC->x58->x48(p->xFC, s, s);
        p->x100->x58->x48(p->x100, s, s);
        p->x104->x58->x48(p->x104, s, s);
        p->x108->x58->x48(p->x108, s, s);
    }
    if (p->x6C4 == 0) {
        func_L00_00710A60(p->x260, 0x3A, 2, 0);
        func_L00_00710A60(p->x260, 0x44, 2, 0);
        func_L00_00710A60(p->x260, 0, 4, 0);
        func_L00_0073A410(p);
        p->x6C4 = 1;
    }
    func_L00_00710CD8(p->x260);
    lbl = func_0045E850(0x1008);
    for (i = 0; i < 0xBE; i++) {
        p->tab[0][i] = -1;
        p->tab[1][i] = -1;
        p->tab[2][i] = -1;
        p->tab[3][i] = -1;
        p->tab[4][i] = -1;
        p->x15A8[i] = 0;
    }
    p->xB8->x58->x20(p->xB8, 2, 0);
    p->xBC->x58->x20(p->xBC, 2, 0);
    p->xC0->x58->x20(p->xC0, 4, 0);
    p->xC4->x58->x20(p->xC4, 4, 0);
    p->xC8->x58->x20(p->xC8, 4, 0);
    p->xCC->x58->x20(p->xCC, 4, 0);
    p->xD0->x58->x20(p->xD0, 4, 0);
    p->xD4->x58->x20(p->xD4, 4, 0);
    p->xD8->x58->xA0(p->xD8, 1);
    p->xD8->x58->x80(p->xD8, 1, &lbl);
    p->xD8->x58->x20(p->xD8, 3, 0);
    p->xDC->x58->x7C(p->xDC);
    p->xDC->x58->x20(p->xDC, 3, 0);
    p->xE0->x58->x20(p->xE0, 2, 0);
    p->xE4->x58->x20(p->xE4, 2, 0);
    p->xE8->x58->x20(p->xE8, 2, 0);
    p->xF0->x58->x20(p->xF0, 3, 0);
    p->xF4->x58->x20(p->xF4, 3, 0);
    p->xF8->x58->x20(p->xF8, 2, 0);
    p->xFC->x58->x20(p->xFC, 2, 0);
    p->x100->x58->x20(p->x100, 2, 0);
    p->x104->x58->x20(p->x104, 2, 0);
    p->x108->x58->x20(p->x108, 2, 0);
    func_00506000(p->x240 | 0x18, 0);
    func_00506000(p->x240 | 0x19, 0);
    func_00506000(p->x240 | 0x17, 0);
    D_002234A4->x44->x14 = 0;
    p->x6C6 = 1;
    func_L00_0071F750(p, 9, 0);
    v = p->xA0;
    if (v == 0x21) {
        p->xA0 = 0x1B;
    }
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DF20(p->xB4);
    func_L00_0070DEB0(p->xB0);
    p->x6C5 = 0;
}

