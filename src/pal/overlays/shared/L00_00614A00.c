#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 x0;
    f32 x4;
    f32 x8;
    f32 xC;
    s32 x10;
    s32 x14;
} Sub;

typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    char padC[0x10 - 0xC];
    u128 vec;
    Sub sub;
} Obj;

extern u8 D_00244100[];

extern void func_L00_00620AA8(s32, s32 *, s32 *, u128 *, f32, f32);
extern s32 func_00453D20(s16 *);
extern void func_004915B0(Obj *);
extern s32 func_00476D30(f32, f32, f32, f32);
extern s32 func_L00_005A81B0(u128 *, s32, s32, s32, f32);
extern void func_L00_005EB908(s32, u128, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

void func_L00_00614A00(Obj *o) {
    Sub *s = &o->sub;
    s32 a;
    s32 b;
    f32 t;
    s32 v;

    s->x4 += s->x8;
    func_L00_00620AA8(s->x0, &a, &b, &o->vec, s->x4, s->xC);
    if (func_00453D20(&o->timer) != 0) {
        func_004915B0(o);
        return;
    }
    t = o->timer;
    if (t < 6.25f) {
        o->result = func_00476D30(0.7f, 0.7f, 0.7f, t * 0.08f / 6.25f);
    }
    v = func_L00_005A81B0(&o->vec, 0x1000, s->x14, 0, 0.15f);
    func_L00_005EB908(s->x14, o->vec, D_00244100, v, 0, 0x80801, 2, 1, -1, 2.0f, 1.0f, 1.0f);
}
