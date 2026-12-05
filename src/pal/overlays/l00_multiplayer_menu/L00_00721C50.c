#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x7C - 0x4C];
    void (*x7C)(VObj *);
    u8 pad80[0xA0 - 0x80];
    void (*xA0)(VObj *, s32);
    u8 padA4[0xE4 - 0xA4];
    void (*xE4)(VObj *);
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
    VObj *xB8;
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    VObj *xD4[11];
    VObj *x100;
    VObj *x104;
    VObj *x108;
    VObj *x10C;
    VObj *x110;
    u8 pad114[0x240 - 0x114];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
} Obj;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

typedef struct {
    s32 x0;
    u8 pad4[0x14];
} Ent;

extern State D_00171DB8;
extern Ent D_001E0CF0[];
extern u8 D_00220AD1;
extern u8 D_00220AD0;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FFC0(s32, f32, f32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern s32 func_00506000(s32, s32);
extern void func_L00_0071F230(Obj *);
extern s32 func_0045E850(s32);
extern void func_L00_007229C8(Obj *);
extern s32 func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);

void func_L00_00721C50(Obj *p) {
    s32 i;
    s32 found;
    s32 t;
    Ent *e;

    func_L00_0071FC90(p, 0x36, 0xFFFFFFFF);
    if (D_00171DB8.xBD == 4) {
        func_L00_0071FFC0(p->x240 | 0x38, -0.01f, 0.0f);
    }
    func_L00_0071FD20(p, 2, 1, 0x32, 0x33);
    func_L00_0071FD20(p, 3, 2, 3, 4);
    func_00506000(p->x240 | 0x23, 0);
    func_00506000(p->x240 | 0x24, 0);
    func_00506000(p->x240 | 0x22, 0);
    func_L00_0071F230(p);
    if (D_00171DB8.xBD == 3) {
        f32 s = 0.9f;
        p->x10C->x58->x48(p->x10C, s, s);
        p->x110->x58->x48(p->x110, s, s);
    } else if (D_00171DB8.xBD == 5) {
        p->x110->x58->xE8(p->x110, func_0045E850(0x23C1));
    }
    p->xC0->x58->x7C(p->xC0);
    p->xC0->x58->x20(p->xC0, 3, 0);
    p->xC0->x58->xA0(p->xC0, 1);
    p->xB8->x58->x20(p->xB8, 1, 0);
    for (i = 0; i < 11; i++) {
        p->xD4[i]->x58->xE4(p->xD4[i]);
    }
    p->x104->x58->x20(p->x104, 1, 0);
    found = 0;
    e = D_001E0CF0;
    do {
        t = e->x0 >= 0;
        t |= found;
        found = t != 0;
        if (found) {
            break;
        }
        e++;
    } while ((s32)e < (s32)&D_001E0CF0[11]);
    if (found) {
        p->xCC->x58->x20(p->xCC, 4, 0);
    } else {
        p->xCC->x58->x20(p->xCC, 3, 0);
    }
    func_L00_007229C8(p);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DF20(p->xB4);
    func_L00_0070DEB0(p->xB0);
    p->x260 = -1;
}
