/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 pad[0x14];
    s32 (*f14)(void *, s32);
} TypeVtable;

typedef struct {
    u8 pad[0x8];
    TypeVtable *f8;
} TypeObj;

typedef struct {
    u8 pad[0x58];
    TypeObj *f58[0x23];
} Type1;

extern TypeObj *func_005005E8(void *arg0, s32 arg1);
extern void func_005015B8(void *arg0);
extern s32 func_005015C8(void *arg0);

extern s32 D_00220B50;

static inline TypeObj *cast_obj(TypeObj *obj) {
    if (obj != 0 && obj->f8->f14(obj, D_00220B50) != 0) {
        return obj;
    }
    return 0;
}

static inline TypeObj *get_slot(TypeObj **slot) {
    return *slot;
}

static inline void set_slot(TypeObj **slot, TypeObj *val) {
    if (*slot != 0) {
        func_005015C8(*slot);
    }
    *slot = val;
    func_005015B8(val);
}

/* Looks up and validates an object for slot arg1, stores it with refcounting, and returns 1 on success. */
s32 func_004FFC80(Type1 **arg0, s32 arg1, s32 arg2) {
    TypeObj *checked;

    if ((u32)arg1 < 0x23) {
        if (get_slot(&(*arg0)->f58[arg1]) != 0) {
            return 0;
        }
        checked = cast_obj(func_005005E8(arg0, arg2));
        if (checked == 0) {
            return 0;
        }
        set_slot(&(*arg0)->f58[arg1], checked);
        return 1;
    }
    return 0;
}
