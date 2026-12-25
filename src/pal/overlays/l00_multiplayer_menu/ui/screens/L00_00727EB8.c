#include "common.h"
#include "names/pal/core.h"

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
extern s32 libc_sprintf(char *, const char *, ...);
extern void func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);

/* Sets up the leader screen: shows the clan name, fills the option and button widgets, registers
   the header widgets and resets the selection state. */
void func_L00_00727EB8(Obj *screen) {
    Pair arg;
    Pair text;
    char buf[80];
    s32 i;

    func_L00_0071FC90(screen, 0x39, 0xFFFFFFFF);
    if (D_00171DB8.xBD == 4) {
        func_L00_0071FFC0(screen->x240 | 0x3B, -0.01f, 0.0f);
    }
    screen->xC0->x58->xE8(screen->xC0, D_002234A4->x3C + 4);
    text.a = D_00220F58;
    text.b = func_0045E850(0x1A5A);
    arg = text;
    screen->xBC->x58->x80(screen->xBC, 2, &arg);
    screen->xBC->x58->x20(screen->xBC, 3, 0);
    screen->xBC->x58->xA0(screen->xBC, 1);
    screen->xBC->x58->x54(screen->xBC, 0);
    screen->xD8->x58->x20(screen->xD8, 4, 0);
    screen->xDC->x58->x20(screen->xDC, 3, 0);
    screen->xE0->x58->x20(screen->xE0, 4, 0);
    screen->xE4->x58->x20(screen->xE4, 4, 0);
    screen->xE8->x58->x20(screen->xE8, 2, 0);
    screen->xEC->x58->x20(screen->xEC, 2, 0);
    if (D_00171DB8.xBD == 5) {
        f32 s = 0.8f;
        screen->x100->x58->x48(screen->x100, s, s);
    } else if (D_00171DB8.xBD == 3) {
        f32 s = 0.9f;
        screen->x100->x58->x48(screen->x100, s, s);
    }
    for (i = 0; i < 4; i++) {
        screen->xC8[i]->x58->x20(screen->xC8[i], 2, 0);
        screen->xC8[i]->x58->x54(screen->xC8[i], 0);
    }
    libc_sprintf(buf, D_00220F60, func_0045E850(0x1334), func_0045E850(0x1335));
    screen->xC8[1]->x58->x28(screen->xC8[1], buf);
    libc_sprintf(buf, D_00220F60, func_0045E850(0x1336), func_0045E850(0x1337));
    screen->xD0->x58->x28(screen->xD0, buf);
    func_L00_0071FD20(screen, 4, 1, 0x35, 0x36);
    func_L00_0071FD20(screen, 5, 2, 3, 0xFFFFFFFF);
    func_L00_0071F230(screen);
    func_L00_0071F750(screen, 0xA, 0);
    screen->x474 = -1;
    screen->x478 = -1;
    screen->x36C = 0xA;
    {
        s32 one = 1;
        screen->x260 = one;
    }
    screen->x370 = 0;
    screen->xB4->x58->x20(screen->xB4, 1, 0);
    screen->xB0->x58->x20(screen->xB0, 1, 0);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DF20(screen->xB4);
    func_L00_0070DEB0(screen->xB0);
}
