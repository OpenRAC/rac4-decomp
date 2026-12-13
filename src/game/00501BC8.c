#include "common.h"

typedef struct Context {
    u8 prefix[0x14];
    s32 index;
} Context;
typedef struct Manager {
    s32 first;
    Context *context;
} Manager;
typedef struct Rect {
    f32 x, y, z, w;
} Rect;

extern Manager D_00222038[];
extern void *func_005010E0(void);
extern s32 func_00448A68(s32);
extern void *func_00448A20(s32);
extern void func_004E7A70(s32, s32, s32, s32);
extern f32 D_00220AE4, D_00220AE8, D_00220AEC, D_00220AF0;
extern Rect D_00335EE0[];
/* Keep the retail gp-relative load. The strong definition is in src/pal/game/00502BB8.c. */
s32 D_00220B04 __attribute__((weak)) = 0;

/* Scale the current view rectangle to screen units and pass it to func_004E7A70. */
void func_00501BC8(void)
{
    Manager *m = D_00222038;
    Context *state;
    f32 *v;
    Rect *t;

    if (!m->context)
        m = func_005010E0();
    state = m->context;
    v = func_00448A20(func_00448A68(state ? state->index : -1));
    t = &D_00335EE0[D_00220B04];
    func_004E7A70((s32)(t->x * D_00220AE4 + v[0] * D_00220AEC),
                  (s32)(t->z * D_00220AE4 + v[0] * D_00220AEC),
                  (s32)(t->y * D_00220AE8 + v[2] * D_00220AF0),
                  (s32)(t->w * D_00220AE8 + v[2] * D_00220AF0));
}
