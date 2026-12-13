#include "common.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x20];
    void (*setState)(Widget *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*setScale)(Widget *, f32, f32);
    u8 pad4C[0xE8 - 0x4C];
    void (*setText)(Widget *, char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct Obj {
    u8 pad0[0xC8];
    Widget *xC8;
    Widget *xCC[5];
    u8 padE0[0x240 - 0xE0];
    s32 x240;
    u8 pad244[0x4B1 - 0x244];
    u8 x4B1[0x50];
} Obj;

typedef struct Pair {
    s32 a;
    char *b;
} Pair;

typedef struct Pairs {
    Pair p[3];
} Pairs;

extern char D_00221228[];
extern u8 D_00171D38[];

extern void func_L00_0071BE28(Obj *, s32, u32);
extern void func_L00_0071B3C8(Obj *);
extern void *func_0011A518(void *, s32, s32);
extern char *func_0045E038(s32);
extern s32 func_L00_0069D318(s32, char *);
extern void func_L00_007458C8(Obj *);
extern void func_L00_00745AC8(Obj *);

void func_L00_007455E0(Obj *self) {
    Pairs arr;
    Pairs t;
    u32 i;
    s32 j;

    func_L00_0071BE28(self, 0x1A, 0xFFFFFFFF);
    self->xC8->vt->setText(self->xC8, D_00221228);
    self->xC8->vt->setState(self->xC8, 2, 0);
    func_L00_0071B3C8(self);
    func_0011A518(&t.p[0], 0, 8);
    t.p[0].a = 0x2C;
    t.p[0].b = func_0045E038(0x240D);
    func_0011A518(&t.p[1], 0, 8);
    t.p[1].a = 0x2B;
    t.p[1].b = D_00221228;
    func_0011A518(&t.p[2], 0, 8);
    t.p[2].a = 0x2A;
    t.p[2].b = func_0045E038(0x100);
    arr = t;
    for (i = 0; i < 3; i++) {
        func_L00_0069D318(self->x240 | arr.p[i].a, arr.p[i].b);
    }
    if (D_00171D38[0xBD] == 2) {
        for (j = 0; j < 5; j++) {
            self->xCC[j]->vt->setScale(self->xCC[j], 0.9f, 0.9f);
        }
    }
    func_L00_007458C8(self);
    func_L00_00745AC8(self);
    func_0011A518(self->x4B1, 0, 0x50);
}
