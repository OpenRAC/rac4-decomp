#include "common.h"
#include "names/pal/level_00.h"

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    f32 f14;
    s32 f18;
} Type2;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad24[8];
    s32 f2C;
    u8 f30;
    u8 f31;
    u8 f32;
} Type4;

extern void func_L00_00599F58(void);
extern void func_L00_00597830(void *, void *, void *, s32, s32, s32, s32);
extern void func_L00_00597EF8(void *, void *, void *, s32);
extern Type2 D_0022C790[];
extern Type4 scene_screen[];
extern s16 D_001DFCCA[];
s32 D_0021E294 = 0;
s32 D_0021E2F4 = 0;

void func_L00_00598C18(void) {
    Type2 *s;

    D_0022C790[0].f0 = 0;
    D_0022C790[0].f4 = 0;
    D_0022C790[0].f8 = 0;
    D_0022C790[0].fC = 0;
    D_0022C790[0].f10 = 0;
    D_0022C790[0].f11 = 0;
    D_0022C790[0].f14 = 1.0f;
    D_0022C790[0].f18 = 1;
    scene_screen[0].f20 = D_0021E294;
    scene_screen[0].f2C = 1;
    if (D_0021E2F4 != 0) {
        scene_screen[0].f30 = 9;
        scene_screen[0].f31 = 1;
        scene_screen[0].f32 = 1;
    } else {
        scene_screen[0].f30 = 0;
        scene_screen[0].f31 = 0;
        scene_screen[0].f32 = 0;
    }
    if (D_001DFCCA[0] != 0) {
        func_L00_00599F58();
    }
    s = D_0022C790;
    if (s->f0 != 0) {
        func_L00_00597830(s->f0, s->f8, s->fC, s->f10, 0, 1, 0);
    } else if (s->f4 != 0) {
        func_L00_00597EF8(s->f4, s->f8, s->fC, s->f10);
    }
}
