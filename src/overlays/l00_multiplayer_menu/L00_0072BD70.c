#include "common.h"
typedef struct {
    void *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9;
} Ptr10;
typedef struct {
    u8 pad0[0x20];
    void (*m20)(void *, s32, s32);
    u8 pad24[0x30];
    void (*m54)(void *, s32);
    void (*m58)(void *, s32, f32, f32);
    u8 pad5C[4];
    void (*m60)(void *, s32, s32);
    u8 pad64[0x40];
    void (*mA4)(void *, s32);
    u8 padA8[0x24];
    void (*mCC)(void *, s32);
    u8 padD0[0x18];
    void (*mE8)(void *, u8 *);
    u8 padEC[0x40];
    s32 (*m12C)(void *, s32, ...);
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
    u8 pad0[0xA0];
    s32 fA0;
    u8 padA4[0xC];
    Obj *fB0;
    Obj *fB4;
    Obj *fB8;
    Obj *fBC;
    Obj *fC0;
    Obj *fC4;
    Obj *fC8;
    Obj *fCC;
    Obj *fD0;
    Obj *fD4;
    Obj *fD8;
    Obj *fDC;
    Obj *fE0;
    Obj *fE4;
    Obj *fE8;
    Obj *fEC;
    Obj *fF0;
    Obj *fF4;
    Obj *fF8;
    Obj *fFC;
    Obj *f100;
    Obj *f104;
    Obj *f108;
    Obj *f10C;
    Obj *f110;
    Obj *f114;
    Obj *f118;
    Obj *f11C;
    Obj *f120;
    Obj *f124;
    Obj *f128;
    Obj *f12C;
    Obj *f130;
    Obj *f134;
    Obj *f138;
    Obj *f13C;
    Obj *f140;
    Obj *f144;
    Obj *f148;
    Obj *f14C;
    Obj *f150;
    Obj *f154;
    u8 pad158[0xE8];
    s32 f240;
    u8 pad244[0x1C];
    u8 f260[0x40];
    u8 f2A0;
    s32 f2A4[1];
} Arg0;

typedef struct {
    u8 pad0[0x38];
    s32 f38;
    u8 pad3C[0x160];
    u8 f19C[1];
} Profile;

extern Pair2 D_00220F40;
extern void func_L00_0071BE28(void*, s32, u32);
extern void func_L00_0071B3C8(void*);
extern s32 func_L00_0069D318(s32, s32);
extern void func_L00_0071B8E8(void*, s32, s32);
extern void func_00504F68(s32, s32);
extern void func_L00_0072E620(void*);
extern void func_L00_0072EC88(void*);
extern void func_L00_0072D140(void*);
extern void func_L00_0072EF78(void *, s32 *);
extern Profile D_00172160;
extern u8 *D_002233A4;
extern u8 D_00220A60;
extern s8 D_00220A20;
extern s8 D_00220A21;
extern void *func_0011A9EC(void *, void *);
extern s32 func_0011D920(void *, const char *, ...);
extern const char *func_0045E038(s32);
extern void *func_L00_0070A138(void *);
extern void *func_L00_0070A0C8(void *);

/* Open the page: put its controls into their first states, fill in the name, and select the first line. */
void func_L00_0072BD70(Arg0 *arg0) {
    Pair2 sp0;
    s32 i;
    u32 u;
    Obj **arr;

    func_L00_0071BE28(arg0, 0x2D, 0xFFFFFFFFU);
    func_L00_0071B3C8(arg0);

    sp0 = D_00220F40;
    for (u = 0; u < 2; u++) {
        func_L00_0069D318(arg0->f240 | sp0.items[u].a, sp0.items[u].b);
    }

    func_L00_0071B8E8(arg0, 0x22, 0);

    arg0->f13C->vtable->m20(arg0->f13C, 4, 0);
    arg0->f140->vtable->m20(arg0->f140, 4, 0);
    arg0->f144->vtable->m20(arg0->f144, 4, 0);
    arg0->f148->vtable->m20(arg0->f148, 2, 0);
    arg0->f14C->vtable->m20(arg0->f14C, 2, 0);
    arg0->f150->vtable->m20(arg0->f150, 2, 0);
    arg0->f154->vtable->m20(arg0->f154, 2, 0);
    arg0->fB4->vtable->m20(arg0->fB4, 1, 0);
    arg0->fB0->vtable->m20(arg0->fB0, 1, 0);

    arr = &arg0->fB8;
    for (i = 0; i < 32; i++) {
        arr[i]->vtable->m54(arr[i], 0);
        arr[i]->vtable->m60(arr[i], 0x40, 1);
    }

    arg0->fB8->vtable->m58(arg0->fB8, 1, 1.0f, 0.0f);
    arg0->fBC->vtable->m58(arg0->fBC, 1, 0.25f, 0.0f);
    arg0->fC0->vtable->m58(arg0->fC0, 1, 0.25f, 0.0f);
    arg0->fC4->vtable->m58(arg0->fC4, 1, 0.25f, 0.0f);
    arg0->fCC->vtable->m58(arg0->fCC, 1, 0.25f, 0.0f);
    arg0->fD0->vtable->m58(arg0->fD0, 1, 0.25f, 0.0f);
    arg0->fD4->vtable->m58(arg0->fD4, 1, 0.25f, 0.0f);
    arg0->f120->vtable->m58(arg0->f120, 1, 0.25f, 0.0f);
    arg0->f100->vtable->m58(arg0->f100, 1, 0.25f, 0.0f);
    arg0->f104->vtable->m58(arg0->f104, 1, 0.25f, 0.0f);
    arg0->f130->vtable->m58(arg0->f130, 1, 0.25f, 0.0f);

    func_00504F68(arg0->f240 | 0x18, 0);
    func_00504F68(arg0->f240 | 0x19, 0);
    func_00504F68(arg0->f240 | 0x17, 0);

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
    arg0->f130->vtable->m20(arg0->f130, 0, 0);
    arg0->f134->vtable->m20(arg0->f134, 0, 0);
    arg0->fC8->vtable->m20(arg0->fC8, 0, 0);

    arg0->f138->vtable->m12C(arg0->f138, 0xA, (Ptr10){
        arg0->fB8, arg0->fBC, arg0->fC0, arg0->fC4, arg0->fCC,
        arg0->fD0, arg0->fD4, arg0->fD8, arg0->fDC, arg0->fE0
    });

    if (arg0->f2A0 != 0) {
        u8 *end;

        D_00172160.f38++;
        func_0011A9EC(arg0->f260, D_00172160.f19C);
        end = &arg0->f260[0xE];
        arg0->f260[0xF] = 0;
        while (end > arg0->f260 && *end == ' ') {
            *end-- = 0;
        }
        func_L00_0072EF78(arg0, arg0->f2A4);
        arg0->fC4->vtable->m20(arg0->fC4, 3, 0);
    } else {
        s32 slot;

        D_00172160.f38 = 0;
        slot = *(s32 *)(D_002233A4 + 0x34) + 4;
        func_0011D920(arg0->f260, func_0045E038(0x1423), 0xA, slot);
        arg0->fC4->vtable->m20(arg0->fC4, 4, 0);
    }

    if (D_00220A60 != 0) {
        arg0->fBC->vtable->mCC(arg0->fBC, 2);
        arg0->f120->vtable->mA4(arg0->f120, 1);
        arg0->f104->vtable->mA4(arg0->f104, 1);
    }
    arg0->fB8->vtable->mE8(arg0->fB8, arg0->f260);

    func_L00_0072E620(arg0);
    func_L00_0072EC88(arg0);
    func_L00_0072D140(arg0);

    func_00504F68(arg0->f240 | 0x40, 0);
    func_00504F68(arg0->f240 | 0x36, 0);
    if (arg0->fA0 == 0x12) {
        arg0->fA0 = 0x1B;
    }
    D_00220A21 = 1;
    D_00220A20 = 1;
    func_L00_0070A138(arg0->fB4);
    func_L00_0070A0C8(arg0->fB0);
}
