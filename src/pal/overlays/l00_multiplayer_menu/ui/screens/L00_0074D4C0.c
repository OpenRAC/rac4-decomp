#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    u8 pad58[0xE8 - 0x58];
    void (*xE8)(VObj *, void *);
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
    u8 padD0[0x240 - 0xD0];
    s32 x240;
} Obj;

extern u8 D_00171E75[];
extern u8 D_002213A0[];

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern s32 func_00506000(s32, s32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_005BECE0(s32);
extern void func_L00_0074D9D0(Obj *);
extern void func_L00_0074DA38(Obj *);

void func_L00_0074D4C0(Obj *p) {
    func_L00_0071FC90(p, 0x14, 0xFFFFFFFF);
    p->xB8->x58->x20(p->xB8, 2, 0);
    p->xB8->x58->xE8(p->xB8, D_002213A0);
    p->xB8->x58->x54(p->xB8, 0);
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xBC->x58->x20(p->xBC, 2, 0);
    p->xC0->x58->x54(p->xC0, 0);
    p->xC0->x58->x20(p->xC0, 2, 0);
    p->xC4->x58->x54(p->xC4, 0);
    p->xC4->x58->x20(p->xC4, 2, 0);
    p->xC8->x58->x54(p->xC8, 0);
    p->xC8->x58->x20(p->xC8, 2, 0);
    p->xCC->x58->x54(p->xCC, 0);
    p->xCC->x58->x20(p->xCC, 2, 0);
    func_00506000(p->x240 | 0x10, 0);
    func_00506000(p->x240 | 0x11, 0);
    func_00506000(p->x240 | 0xF, 0);
    func_L00_0071FD20(p, 0, 1, 9, 0xA);
    func_L00_0071FD20(p, 1, 2, 3, 0xFFFFFFFF);
    if (D_00171E75[0] == 3) {
        f32 s = 0.9f;
        p->xC4->x58->x48(p->xC4, s, s);
        p->xC8->x58->x48(p->xC8, s, s);
        p->xCC->x58->x48(p->xCC, s, s);
    } else if (D_00171E75[0] == 1) {
        p->xC0->x58->x48(p->xC0, 0.9f, 0.9f);
    }
    func_L00_0071F230(p);
    func_L00_005BECE0(0);
    func_L00_0074D9D0(p);
    func_L00_0074DA38(p);
}
