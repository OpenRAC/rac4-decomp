#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    s32 (*x20)(VObj *, s32, s32);
    void (*x24)(VObj *, s32, s32);
    void (*x28)(VObj *, u8 *);
    u8 pad2C[0x48 - 0x2C];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB4 - 0xA4];
    VObj *xB4;
    VObj *xB8;
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    VObj *xD4;
    u8 padD8[0x240 - 0xD8];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
} Obj;

extern u8 D_00171D38[];
u8 D_00220FF9 = 1;
f32 D_0022329C = 0;
f32 D_002232A0 = 0;

extern void func_L00_0071BE28(Obj *, s32, u32);
extern void func_L00_0071B3C8(Obj *);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern s32 func_00504F68(s32, s32);
extern u8 *func_0045E038(s32);
extern s32 func_L00_0069D318(s32, u8 *);
extern s32 func_L00_0069BED8(s32, f32, f32);
extern s32 func_L00_0069C340(s32, f32 *, f32 *);
extern void func_L00_00708418(s32);

void func_L00_00732898(Obj *p) {
    func_L00_0071BE28(p, 0x18, 0xFFFFFFFF);
    p->xC8->x58->x20(p->xC8, 2, 0);
    p->xB4->x58->x20(p->xB4, 2, 0);
    p->xB8->x58->x20(p->xB8, 2, 0);
    p->xBC->x58->x20(p->xBC, 2, 0);
    p->xC0->x58->x20(p->xC0, 2, 0);
    {
        f32 sc = 0.8f;
        p->xC4->x58->x48(p->xC4, sc, sc);
    }
    p->xC4->x58->x54(p->xC4, 0);
    p->xC4->x58->x20(p->xC4, 2, 0);
    p->xD4->x58->x54(p->xD4, 0);
    p->xD4->x58->x20(p->xD4, 2, 0);
    p->xD0->x58->x54(p->xD0, 0);
    p->xD0->x58->x20(p->xD0, 2, 0);
    p->xCC->x58->x54(p->xCC, 0);
    p->xCC->x58->x20(p->xCC, 2, 0);
    if (D_00171D38[0xBD] == 4) {
        f32 sc;
        if (D_00220FF9 != 0) {
            D_00220FF9 = 0;
            func_L00_0069C340(p->x240 | 0x1B, &D_0022329C, &D_002232A0);
            D_0022329C += 0.03f;
        }
        func_L00_0069BED8(p->x240 | 0x1B, D_0022329C, D_002232A0);
        sc = 0.9f;
        p->xC8->x58->x48(p->xC8, sc, sc);
        p->xCC->x58->x48(p->xCC, sc, sc);
        p->xD0->x58->x48(p->xD0, sc, sc);
        p->xD4->x58->x48(p->xD4, sc, sc);
    }
    func_00504F68(p->x240 | 0x2B, 0);
    func_00504F68(p->x240 | 0x2A, 0);
    func_00504F68(p->x240 | 0x28, 0);
    func_00504F68(p->x240 | 0x27, 0);
    func_00504F68(p->x240 | 0x26, 0);
    func_L00_0069D318(p->x240 | 0x23, func_0045E038(0x2EAC));
    func_L00_0069D318(p->x240 | 0x1E, func_0045E038(0x2EAB));
    func_00504F68(p->x240 | 0x24, 0);
    func_00504F68(p->x240 | 0x11, 1);
    func_L00_0071BEB8(p, 0x20, 1, 0x16, 0x17);
    func_L00_0071B3C8(p);
    func_L00_00708418(D_00171D38[0xBD]);
    p->x260 = 1;
    p->xA0 = 0x1A;
    p->xB4->x58->x28(p->xB4, func_0045E038(0x2EB0));
    p->xB4->x58->x24(p->xB4, 3, 0);
    p->xB8->x58->x28(p->xB8, func_0045E038(0x2EB0));
    p->xB8->x58->x24(p->xB8, 3, 0);
    p->xBC->x58->x28(p->xBC, func_0045E038(0x2EB0));
    p->xBC->x58->x24(p->xBC, 3, 0);
    p->xC0->x58->x28(p->xC0, func_0045E038(0x2EB0));
    p->xC0->x58->x24(p->xC0, 3, 0);
}
