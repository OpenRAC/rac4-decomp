#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Object Object;
typedef struct {
    u8 pad0[0x320];
    Object *target;
} Data;

struct Object {
    u8 pad0[0x10];
    u128 q10;
    u8 pad20[0x8C];
    Data *data;
};

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x9B];
    s16 fBC;
} Type3;

typedef struct {
    u8 pad0[0x18];
    Type3 *f18;
} Type4;

extern Type4 D_L01_00242440;

extern void func_004EE000(s32 owner_id);
extern s32 func_004416B0(u128 *, u128 *, s32, void *, s32);
extern void func_00473A88(void *o, s32 state, s32 type);
extern void func_004EF188(void);

static inline s32 func_L01_0050DA28_in_state(Type3 *m, s32 state)
{
    return m->f20 == state;
}

static inline void func_L01_0050DA28_wake(u8 targetable)
{
    if (targetable && func_L01_0050DA28_in_state(D_L01_00242440.f18, 3)) {
        func_00473A88(D_L01_00242440.f18, 4, -1);
    }
}

static inline s32 func_L01_0050DA28_trace(u128 *from, u128 *to, Object *obj)
{
    s32 hit;
    s32 found;
    Type3 *m;

    func_004EE000(-1);
    hit = func_004416B0(from, to, 0, obj, 0);
    if (hit != 0) {
        found = 0;
        m = D_L01_00242440.f18;
        if (m != 0 && m->f20 != 0xFE && m->f20 != 0xFD && (m->fBC == 0x186D || m->fBC == 0x10A9)) {
            found = 1;
        }
        func_L01_0050DA28_wake(found);
    }
    func_004EF188();
    return hit;
}

s32 func_L01_0050DA28(Object *obj)
{
    u128 from;
    u128 to;
    Object *target;
    Object **targetSlot;
    s32 hit;
    Type3 *m;

    from = obj->q10;
    targetSlot = &obj->data->target;
    target = *targetSlot;
    if (!target) {
        return 1;
    }
    to = target->q10;
    hit = func_L01_0050DA28_trace(&from, &to, obj);
    if (hit != 0) {
        m = D_L01_00242440.f18;
        if (m != 0 && (m->fBC == 0x2689 || m->fBC == 0x2510)) {
            return 0;
        }
    }
    return 1;
}
