#include "common.h"

typedef struct {
    s32 *f00[5];
    s32 f14;
} Type2;

typedef struct {
    s32 f00;
    Type2 *f04;
} Type1;

typedef struct {
    void *pad[5];
    s32 (*f14)(void *, s32);
} Type3Vtable;

typedef struct {
    u8 pad00[0x8];
    Type3Vtable *vtable;
    u8 pad0C[0x46];
    s16 f52;
} Type3;

extern s32 func_00430E80(u32 key);
extern void *func_005005E8(s32 *arg0, s32 arg1);
extern void *func_005010E0(void);
extern s32 func_00504238(s32 handle, f32 a, f32 b);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_005054F8(u32 id, s32 amount);
extern s32 func_005058E0(u32 id, f32 a, f32 b);

extern Type1 D_222038[];
extern s32 D_00220B5C;

static inline Type1 *get_mgr(void) {
    if (D_222038->f04 != 0) {
        return D_222038;
    }
    return (Type1 *)func_005010E0();
}

/* Updates widget transform, color, scale, and amount, then clears field 0x52 on the looked-up object. */
s32 func_00506930(s32 a, u32 b, s32 c, f32 x, f32 y, f32 z, f32 w) {
    s32 ok = func_00430E80(a);
    s32 t = func_00504238(a, x, y) != 0;
    Type2 *tbl;
    s32 *arg;
    Type3 *obj;
    Type3 *casted;

    if (!ok) t = 0;
    ok = t;
    t = func_00505328(a, b) != 0;
    ok = ok & t;
    t = func_005058E0(a, z, w) != 0;
    ok = ok & t;
    t = func_005054F8(a, c) != 0;
    ok = ok & t;

    tbl = get_mgr()->f04;
    if (tbl != 0) {
        arg = tbl->f00[tbl->f14];
    } else {
        arg = 0;
    }
    obj = (Type3 *)func_005005E8(arg, a);
    if (obj != 0 && obj->vtable->f14(obj, D_00220B5C) != 0) {
        casted = obj;
    } else {
        casted = 0;
    }
    casted->f52 = 0;
    return ok;
}
