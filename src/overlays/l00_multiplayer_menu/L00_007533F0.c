#include "common.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s32 f4;
} SubEntry8;

typedef struct {
    s32 f0;
    SubEntry8 f4[3];
    u8 f1C;
    char f1D[0x10];
    char f2D[0x10];
    u8 f3D;
    u8 pad3E;
    u8 f3F;
    u8 f40;
    u8 pad41[0x11F];
    u8 f160;
    u8 f161;
    s16 f162;
    u8 pad164[0x7C];
} Entry3DB030;

typedef struct {
    u8 pad0[0x74];
    void (*f74)(void *, s32);
    s32 (*f78)(void *);
    u8 pad7C[0x28];
    void (*fA4)(void *, s32);
    s32 (*fA8)(void *);
    u8 padAC[0x24];
    void (*fD0)(void *, s32);
    void (*fD4)(void *, s32);
    s32 (*fD8)(void *);
    u8 padDC[0xC];
    void (*fE8)(void *, char *);
    u8 padEC[0x8];
    char *(*fF4)(void *);
    u8 padF8[0x24];
    s32 (*f11C)(void *, s32);
    f32 (*f120)(void *);
} WidgetVtbl;

typedef struct {
    u8 pad0[0x58];
    WidgetVtbl *vtbl;
} Widget;

typedef struct {
    u8 pad0[0xB0];
    Widget *fB0;
    Widget *fB4;
    Widget *fB8;
    Widget *fBC;
    Widget *fC0;
    Widget *fC4;
    Widget *fC8;
    Widget *fCC;
    Widget *fD0;
    Widget *fD4;
    Widget *fD8;
    Widget *fDC;
    u8 padE0[0x160];
    s32 f240;
    u8 pad244[0x28];
    s32 f26C[5];
} Screen753;

s32 D_002213B8 __attribute__((weak)) = 0;
s32 D_002213C0 __attribute__((weak)) = 0;
extern Entry3DB030 D_003DB030[];
extern char D_002215A8[];
extern char D_002215B0[];
extern u32 D_004FC530[];
extern s32 D_004FC560[];

extern void *func_0011A518(void *, s32, s32);
extern s32 func_0011AB04(const char *);
extern char *func_0011AFC8(char *, const char *, s32);
extern char *func_0011A5D0(char *, const char *);
extern char *func_0011A9EC(char *, const char *);
extern s32 func_L00_007646F0(const char *, s32, const char *, f32);

void func_L00_007533F0(Screen753 *a0, s32 a1) {
    Entry3DB030 *entry = &D_003DB030[D_002213B8];

    if (a1 == 0) {
        char buf[0x50];
        s32 len;
        s32 w;
        f32 scale;
        s32 fit;
        s32 i;

        func_0011A518(buf, 0, 0x50);
        len = func_0011AB04(entry->f1D);
        w = a0->fB0->vtbl->f11C(a0->fB0, a0->f240);
        scale = a0->fB0->vtbl->f120(a0->fB0);
        fit = func_L00_007646F0(entry->f1D, (s32)((f32)w * 0.6f), D_002215A8, scale);
        func_0011AFC8(buf, entry->f1D, fit);
        if (fit < len) {
            func_0011A5D0(buf, D_002215B0);
        }
        a0->fB0->vtbl->fE8(a0->fB0, buf);

        for (i = 0; i < 5; i++) {
            if (entry->f40 & D_004FC530[i]) {
                a0->f26C[i] = -2;
                a0->fD8->vtbl->fD0(a0->fD8, D_004FC560[i]);
            }
        }

        a0->fB4->vtbl->fA4(a0->fB4, entry->f1C);
        a0->fB8->vtbl->fA4(a0->fB8, entry->f4[entry->f1C].f1);
        a0->fBC->vtbl->fA4(a0->fBC, entry->f4[entry->f1C].f0);
        a0->fC0->vtbl->fD4(a0->fC0, entry->f4[entry->f1C].f4);
        a0->fC4->vtbl->f74(a0->fC4, entry->f161 != 0);
        a0->fC8->vtbl->f74(a0->fC8, entry->f40 & 1);
        a0->fCC->vtbl->fE8(a0->fCC, entry->f2D);
        a0->fD0->vtbl->fA4(a0->fD0, entry->f3D);
        a0->fD4->vtbl->f74(a0->fD4, entry->f3F == 0);
        a0->fD8->vtbl->fA4(a0->fD8, entry->f0);
        a0->fDC->vtbl->fD4(a0->fDC, entry->f162);
        D_002213C0 = entry->f160;
    } else {
        entry->f1C = a0->fB4->vtbl->fA8(a0->fB4);
        entry->f4[entry->f1C].f1 = a0->fB8->vtbl->fA8(a0->fB8) != 0;
        entry->f4[entry->f1C].f0 = a0->fBC->vtbl->fA8(a0->fBC) != 0;
        entry->f4[entry->f1C].f4 = a0->fC0->vtbl->fD8(a0->fC0);
        entry->f161 = a0->fC4->vtbl->f78(a0->fC4);
        if (a0->fC8->vtbl->f78(a0->fC8) != 0) {
            entry->f40 |= 1;
        } else {
            entry->f40 &= ~1;
        }
        func_0011A9EC(entry->f2D, a0->fCC->vtbl->fF4(a0->fCC));
        entry->f3D = a0->fD0->vtbl->fA8(a0->fD0);
        entry->f3F = a0->fD4->vtbl->f78(a0->fD4) ^ 1;
        entry->f0 = a0->fD8->vtbl->fA8(a0->fD8);
        entry->f162 = a0->fDC->vtbl->fD8(a0->fDC);
        entry->f160 = D_002213C0;
    }
}
