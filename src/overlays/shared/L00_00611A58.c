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

extern u8 D_00244000[];

extern void func_L00_0061D970(s32, s32 *, s32 *, u128 *, f32, f32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Obj *);
extern s32 func_00476450(f32, f32, f32, f32);
extern s32 func_L00_005A7230(u128 *, s32, s32, s32, f32);
extern void func_L00_005E8F58(s32, u128, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

void func_L00_00611A58(Obj *o) {
    Sub *s = &o->sub;
    s32 a;
    s32 b;
    f32 t;
    s32 v;

    s->x4 += s->x8;
    func_L00_0061D970(s->x0, &a, &b, &o->vec, s->x4, s->xC);
    if (func_00453508(&o->timer) != 0) {
        func_00490AC8(o);
        return;
    }
    t = o->timer;
    if (t < 7.5f) {
        o->result = func_00476450(0.7f, 0.7f, 0.7f, t * 0.08f / 7.5f);
    }
    v = func_L00_005A7230(&o->vec, 0x1000, s->x14, 0, 0.15f);
    func_L00_005E8F58(s->x14, o->vec, D_00244000, v, 0, 0x80801, 2, 1, -1, 2.0f, 1.0f, 1.0f);
}
