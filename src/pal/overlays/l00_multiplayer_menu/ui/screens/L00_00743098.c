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
    u8 padBC[0xC0 - 0xBC];
    VObj *xC0;
    u8 padC4[0xCC - 0xC4];
    VObj *xCC;
    u8 padD0[0xD4 - 0xD0];
    VObj *xD4[11];
    VObj *x100;
    VObj *x104;
    u8 pad108[0x10C - 0x108];
    VObj *x10C;
    VObj *x110;
    u8 pad114[0x240 - 0x114];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
} Obj;

typedef struct {
    s32 x0;
    u8 pad4[0x14];
} Slot;

extern u8 D_00171E75[];
extern u8 D_00220AD1;
extern u8 D_00220AD0;
extern Slot D_001E0CF0[];

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern s32 func_00506000(s32, s32);
extern void func_L00_0071F230(Obj *);
extern s32 func_0045E850(s32);
extern s32 func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);
extern void func_L00_00743D38(Obj *);

/* Opens the ignore list screen: sets its title and tabs, hides unused elements, clears the
   player details and makes the list reload. */
void func_L00_00743098(Obj *menu) {
    s32 i;
    s32 j;
    u32 t;
    s32 found;
    f32 k;

    func_L00_0071FC90(menu, 0x36, 0xFFFFFFFF);
    func_L00_0071FD20(menu, 2, 1, 0x32, 0x33);
    func_L00_0071FD20(menu, 3, 2, 3, 4);
    func_00506000(menu->x240 | 0x23, 0);
    func_00506000(menu->x240 | 0x24, 0);
    func_00506000(menu->x240 | 0x22, 0);
    menu->xB8->x58->x20(menu->xB8, 1, 0);
    if (D_00171E75[0] == 3) {
        k = 0.9f;
        menu->x10C->x58->x48(menu->x10C, k, k);
        menu->x110->x58->x48(menu->x110, k, k);
    } else if (D_00171E75[0] == 5) {
        menu->x110->x58->xE8(menu->x110, func_0045E850(0x23C1));
    } else if (D_00171E75[0] == 2 || D_00171E75[0] == 4) {
        menu->x100->x58->x20(menu->x100, 1, 0);
    }
    func_L00_0071F230(menu);
    menu->xC0->x58->x7C(menu->xC0);
    menu->xC0->x58->x20(menu->xC0, 3, 0);
    menu->xC0->x58->xA0(menu->xC0, 1);
    for (i = 0; i < 11; i++) {
        menu->xD4[i]->x58->xE4(menu->xD4[i]);
    }
    menu->x104->x58->x20(menu->x104, 1, 0);
    found = 0;
    for (j = 0; !found && j < 11; j++) {
        t = (u32)~D_001E0CF0[j].x0 >> 31;
        t |= found;
        found = t != 0;
    }
    if (found) {
        menu->xCC->x58->x20(menu->xCC, 4, 0);
    } else {
        menu->xCC->x58->x20(menu->xCC, 3, 0);
    }
    func_L00_00743D38(menu);
    menu->xB4->x58->x20(menu->xB4, 1, 0);
    menu->xB0->x58->x20(menu->xB0, 1, 0);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DF20(menu->xB4);
    func_L00_0070DEB0(menu->xB0);
    menu->x260 = -1;
}
