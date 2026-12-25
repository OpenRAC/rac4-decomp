#include "common.h"
#include "names/pal/levels.h"

extern f32 func_00472EB8(f32, f32);
extern void func_L01_00516098(void *);
extern void func_00449A28(void *, void (*)(), void *);
extern void moby_side_screens_draw();

s32 D_00220F30 = 0;
s32 D_00220F34 = 0;
s32 D_00220F38 = 0;
s32 D_00220F40 = 0;
s32 D_00220F50 = 0;
s32 D_00220F60 = 0;
extern s32 D_0021DE3C;
extern s32 D_0022261C;

typedef struct {
    s32 x0;
    s32 x4;
    void *x8;
    s32 xC;
    void *x10;
    void *x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    u8 pad24[0xC];
    f32 x30[2];
    f32 x38[2];
} Data;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0x10];
    u8 x31;
    u8 pad32[2];
    u16 x34;
    u8 pad36[0xAC - 0x36];
    Data *xAC;
} Obj;

void func_L02_004007F8(Obj *o)
{
    Data *d = o->xAC;
    s32 j;
    s32 i;

    if (o->x20 == 0) {
        o->x20 = 1;
        *(void **)((u8 *)d + 0x14) = &D_00220F40;
        *(void **)((u8 *)d + 0x10) = &D_00220F50;
        *(s32 *)((u8 *)d + 0xC) = 4;
        *(s32 *)((u8 *)d + 0x4) = D_00220F30;
        *(s32 *)((u8 *)d + 0x18) = D_00220F34;
        *(s32 *)((u8 *)d + 0x1C) = D_00220F38;
        *(void **)((u8 *)d + 0x8) = &D_00220F60;
        *(s32 *)((u8 *)d + 0x0) = 0;
        *(s32 *)((u8 *)d + 0x20) = D_00220F34;
        for (i = 0; i < 2; i++) {
            d->x30[i] = func_00472EB8(0.01f, 0.14f);
        }
    }
    if (D_0021DE3C == 2) {
        o->x31 = 0;
        o->x34 |= 1;
    } else {
        o->x31 = 1;
        o->x34 &= ~1;
    }
    func_L01_00516098(o);
    if (o->x31) {
        func_00449A28(&D_0022261C, moby_side_screens_draw, o);
    }
    for (j = 0; j < 2; j++) {
        d->x38[j] += d->x30[j] * 0.6743f + d->x30[j] * 0.4366f * d->x30[j] - d->x30[j] * 0.1099f * d->x30[j] * d->x30[j];
        if (1.0f < d->x38[j]) {
            d->x38[j] -= 1.0f;
        }
    }
}
