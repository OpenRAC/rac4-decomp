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

/* Enters the player list screen: sets the frame and widgets, hides the eleven stat rows, enables
   one button if any of 11 entries is set, and gives the list and another widget input focus. */
void func_L00_00721C50(Obj *screen) {
    s32 i;
    s32 found;
    s32 t;
    Ent *e;

    func_L00_0071FC90(screen, 0x36, 0xFFFFFFFF);
    if (D_00171DB8.xBD == 4) {
        func_L00_0071FFC0(screen->x240 | 0x38, -0.01f, 0.0f);
    }
    func_L00_0071FD20(screen, 2, 1, 0x32, 0x33);
    func_L00_0071FD20(screen, 3, 2, 3, 4);
    func_00506000(screen->x240 | 0x23, 0);
    func_00506000(screen->x240 | 0x24, 0);
    func_00506000(screen->x240 | 0x22, 0);
    func_L00_0071F230(screen);
    if (D_00171DB8.xBD == 3) {
        f32 s = 0.9f;
        screen->x10C->x58->x48(screen->x10C, s, s);
        screen->x110->x58->x48(screen->x110, s, s);
    } else if (D_00171DB8.xBD == 5) {
        screen->x110->x58->xE8(screen->x110, func_0045E850(0x23C1));
    }
    screen->xC0->x58->x7C(screen->xC0);
    screen->xC0->x58->x20(screen->xC0, 3, 0);
    screen->xC0->x58->xA0(screen->xC0, 1);
    screen->xB8->x58->x20(screen->xB8, 1, 0);
    for (i = 0; i < 11; i++) {
        screen->xD4[i]->x58->xE4(screen->xD4[i]);
    }
    screen->x104->x58->x20(screen->x104, 1, 0);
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
        screen->xCC->x58->x20(screen->xCC, 4, 0);
    } else {
        screen->xCC->x58->x20(screen->xCC, 3, 0);
    }
    func_L00_007229C8(screen);
    screen->xB4->x58->x20(screen->xB4, 1, 0);
    screen->xB0->x58->x20(screen->xB0, 1, 0);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DF20(screen->xB4);
    func_L00_0070DEB0(screen->xB0);
    screen->x260 = -1;
}
