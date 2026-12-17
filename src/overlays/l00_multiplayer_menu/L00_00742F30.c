#include "common.h"

typedef struct {
    void *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7;
} Ptr8;

typedef struct {
    u8 pad0[0x20];
    void (*m20)(void*, s32, s32);
    u8 pad24[0x30];
    void (*m54)(void*, s32);
    void (*m58)(void*, s32, f32, f32);
    u8 pad5C[4];
    void (*m60)(void*, s32, s32);
    u8 pad64[0xC8];
    s32 (*m12C)(void*, s32, ...);
} VTable;

typedef struct {
    u8 pad0[0x58];
    VTable* vtable;
} Obj;

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    Pair items[2];
} Pair2;

typedef struct {
    u8 pad0[0xB0];
    Obj* fB0;
    Obj* fB4;
    Obj* fB8;
    Obj* fBC;
    Obj* fC0;
    Obj* fC4;
    Obj* fC8;
    Obj* fCC;
    Obj* fD0;
    Obj* fD4;
    Obj* fD8;
    Obj* fDC;
    Obj* fE0;
    Obj* fE4;
    Obj* fE8;
    Obj* fEC;
    Obj* fF0;
    Obj* fF4;
    Obj* fF8;
    Obj* fFC;
    Obj* f100;
    Obj* f104;
    Obj* f108;
    Obj* f10C;
    Obj* f110;
    Obj* f114;
    Obj* f118;
    Obj* f11C;
    Obj* f120;
    Obj* f124;
    Obj* f128;
    Obj* f12C;
    Obj* f130;
    Obj* f134;
    Obj* f138;
    Obj* f13C;
    Obj* f140;
    Obj* f144;
    Obj* f148;
    Obj* f14C;
    u8 pad150[0xF0];
    s32 f240;
} Arg0;

extern Pair2 D_00221208;

extern void func_L00_0071BE28(void*, s32, u32);
extern void func_L00_0071B3C8(void*);
extern s32 func_L00_0069D318(s32, s32);
extern void func_L00_0071B8E8(void*, s32, s32);
extern void func_00504F68(s32, s32);
extern void func_L00_00744530(void*);
extern void func_L00_00744A90(void*);
extern void func_L00_00743D00(void*);

void func_L00_00742F30(Arg0* arg0) {
    Pair2 sp0;
    s32 i;
    u32 u;
    Obj** arr;

    func_L00_0071BE28(arg0, 0x2D, 0xFFFFFFFFU);
    func_L00_0071B3C8(arg0);

    sp0 = D_00221208;
    for (u = 0; u < 2; u++) {
        func_L00_0069D318(arg0->f240 | sp0.items[u].a, sp0.items[u].b);
    }

    func_L00_0071B8E8(arg0, 0x20, 0);

    arg0->f134->vtable->m20(arg0->f134, 4, 0);
    arg0->f138->vtable->m20(arg0->f138, 4, 0);
    arg0->f13C->vtable->m20(arg0->f13C, 4, 0);
    arg0->f140->vtable->m20(arg0->f140, 2, 0);
    arg0->f144->vtable->m20(arg0->f144, 2, 0);
    arg0->f148->vtable->m20(arg0->f148, 2, 0);
    arg0->f14C->vtable->m20(arg0->f14C, 2, 0);
    arg0->fB0->vtable->m20(arg0->fB0, 1, 0);
    arg0->fB4->vtable->m20(arg0->fB4, 1, 0);

    arr = &arg0->fBC;
    for (i = 0x1C; i >= 0; i--) {
        arr[0]->vtable->m54(arr[0], 0);
        arr[0]->vtable->m60(arr[0], 0x40, 1);
        arr++;
    }

    arg0->fB8->vtable->m58(arg0->fB8, 1, 0.25f, 0.0f);
    arg0->fBC->vtable->m58(arg0->fBC, 1, 0.25f, 0.0f);
    arg0->fC4->vtable->m58(arg0->fC4, 1, 0.25f, 0.0f);
    arg0->fC8->vtable->m58(arg0->fC8, 1, 0.25f, 0.0f);
    arg0->fCC->vtable->m58(arg0->fCC, 1, 0.25f, 0.0f);
    arg0->f118->vtable->m58(arg0->f118, 1, 0.25f, 0.0f);
    arg0->fF8->vtable->m58(arg0->fF8, 1, 0.25f, 0.0f);
    arg0->fFC->vtable->m58(arg0->fFC, 1, 0.25f, 0.0f);
    arg0->f128->vtable->m58(arg0->f128, 1, 0.25f, 0.0f);

    func_00504F68(arg0->f240 | 0x18, 0);
    func_00504F68(arg0->f240 | 0x19, 0);
    func_00504F68(arg0->f240 | 0x17, 0);

    arg0->fDC->vtable->m20(arg0->fDC, 0, 0);
    arg0->fE0->vtable->m20(arg0->fE0, 0, 0);
    arg0->fE4->vtable->m20(arg0->fE4, 0, 0);
    arg0->fE8->vtable->m20(arg0->fE8, 0, 0);
    arg0->fEC->vtable->m20(arg0->fEC, 0, 0);
    arg0->fF0->vtable->m20(arg0->fF0, 0, 0);
    arg0->fF4->vtable->m20(arg0->fF4, 0, 0);
    arg0->fF8->vtable->m20(arg0->fF8, 0, 0);
    arg0->fFC->vtable->m20(arg0->fFC, 0, 0);
    arg0->f100->vtable->m20(arg0->f100, 0, 0);
    arg0->f104->vtable->m20(arg0->f104, 0, 0);
    arg0->f108->vtable->m20(arg0->f108, 0, 0);
    arg0->f10C->vtable->m20(arg0->f10C, 0, 0);
    arg0->f110->vtable->m20(arg0->f110, 0, 0);
    arg0->f114->vtable->m20(arg0->f114, 0, 0);
    arg0->f118->vtable->m20(arg0->f118, 0, 0);
    arg0->f11C->vtable->m20(arg0->f11C, 0, 0);
    arg0->f120->vtable->m20(arg0->f120, 0, 0);
    arg0->f124->vtable->m20(arg0->f124, 0, 0);
    arg0->f128->vtable->m20(arg0->f128, 0, 0);
    arg0->f12C->vtable->m20(arg0->f12C, 0, 0);
    arg0->fC0->vtable->m20(arg0->fC0, 0, 0);

    arg0->f130->vtable->m12C(arg0->f130, 8, (Ptr8){
        arg0->fB8, arg0->fBC, arg0->fC4, arg0->fC8,
        arg0->fCC, arg0->fD0, arg0->fD4, arg0->fD8
    });

    func_L00_00744530(arg0);
    func_L00_00744A90(arg0);
    func_L00_00743D00(arg0);

    func_00504F68(arg0->f240 | 0x40, 0);
    func_00504F68(arg0->f240 | 0x36, 0);
}
