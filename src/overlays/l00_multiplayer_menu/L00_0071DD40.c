#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x7C - 0x24];
    void (*x7C)(VObj *);
    u8 pad80[0xA0 - 0x80];
    void (*xA0)(VObj *, s32);
    u8 padA4[0xE4 - 0xA4];
    void (*xE4)(VObj *);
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
    u8 padBC[0xC0 - 0xBC];
    VObj *xC0;
    u8 padC4[0xCC - 0xC4];
    VObj *xCC;
    u8 padD0[0xD4 - 0xD0];
    VObj *xD4[11];
    VObj *x100;
    VObj *x104;
    u8 pad108[0x240 - 0x108];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
} Obj;

typedef struct {
    s32 x0;
    u8 pad4[0x14];
} Slot;

extern u8 D_00220A21;
extern u8 D_00220A20;
extern Slot D_001E0C70[];

extern void func_L00_0071BE28(Obj *, s32, u32);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern s32 func_00504F68(s32, s32);
extern void func_L00_0071B3C8(Obj *);
extern s32 func_L00_0070A0C8(VObj *);
extern void func_L00_0070A138(VObj *);
extern void func_L00_0071EA08(Obj *);

void func_L00_0071DD40(Obj *p) {
    s32 i;
    s32 j;
    u32 t;
    s32 found;

    func_L00_0071BE28(p, 0x36, 0xFFFFFFFF);
    func_L00_0071BEB8(p, 2, 1, 0x32, 0x33);
    func_L00_0071BEB8(p, 3, 2, 3, 4);
    func_00504F68(p->x240 | 0x23, 0);
    func_00504F68(p->x240 | 0x24, 0);
    func_00504F68(p->x240 | 0x22, 0);
    func_L00_0071B3C8(p);
    p->xC0->x58->x7C(p->xC0);
    p->xC0->x58->x20(p->xC0, 3, 0);
    p->xC0->x58->xA0(p->xC0, 1);
    p->xB8->x58->x20(p->xB8, 1, 0);
    for (i = 0; i < 11; i++) {
        p->xD4[i]->x58->xE4(p->xD4[i]);
    }
    p->x104->x58->x20(p->x104, 1, 0);
    found = 0;
    for (j = 0; !found && j < 11; j++) {
        t = (u32)~D_001E0C70[j].x0 >> 31;
        t |= found;
        found = t != 0;
    }
    if (found) {
        p->xCC->x58->x20(p->xCC, 4, 0);
    } else {
        p->xCC->x58->x20(p->xCC, 3, 0);
    }
    func_L00_0071EA08(p);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    D_00220A20 = 1;
    D_00220A21 = 1;
    func_L00_0070A138(p->xB4);
    func_L00_0070A0C8(p->xB0);
    p->x260 = -1;
}
