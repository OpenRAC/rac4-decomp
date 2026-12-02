/* cflags: @ee296 -O2 -G8 -fno-optimize-sibling-calls -fno-schedule-insns */
/* Not matching yet. BYTES 28/120 (20 words differ).
 * The store schedule and registers differ. Level data remains external.
 * Reproduce with
 * python tools/check_func.py --version pal func_L05_004C19F8 nonmatching/pal/l05_dark_cathedral/func_L05_004C19F8.c --diff
 */
#include "common.h"

typedef struct {
    f32 f00, f04, f08, f0C;
} Vector;

typedef struct {
    f32 f00;
    Vector *f04;
    f32 *f08;
    s32 f0C;
    f32 *f10;
    f32 *f14;
    u32 f18;
    u32 f1C;
    u32 f20;
} State;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x8B];
    State *fAC;
} Object;

extern void func_L01_00516098(Object *object);

extern Vector D_L05_003A6CB0[];
extern Vector D_L05_003A6CD0[];
extern Vector D_L05_003A6CF0[];

extern Vector *D_L05_00221F88;
extern u32 D_L05_00221F8C;
extern u32 D_L05_00221F90;
extern f32 D_L05_00221F98[2];
extern f32 D_L05_00221FA0[2];
extern f32 D_L05_00221FA8[2];

extern Vector *D_L05_00221FB0;
extern u32 D_L05_00221FB4;
extern u32 D_L05_00221FB8;
extern f32 D_L05_00221FC0[2];
extern f32 D_L05_00221FC8[2];
extern f32 D_L05_00221FD0[2];

extern Vector *D_L05_00221FD8;
extern u32 D_L05_00221FDC;
extern u32 D_L05_00221FE0;
extern f32 D_L05_00221FE8[2];
extern f32 D_L05_00221FF0[2];
extern f32 D_L05_00221FF8[2];

static inline void initialize(Object *object, Vector **f04, f32 *f08, f32 *f10, f32 *f14, u32 *f18, u32 *f1C)
{
    State *state = object->fAC;
    if (object->f20 == 0) {
        f32 *first = f14;
        f32 *second = f10;
        f32 *third;
        object->f20 = 1;
        state->f14 = first;
        state->f10 = second;
        third = f08;
        state->f0C = 2;
        state->f04 = *f04;
        state->f18 = *f18;
        state->f1C = *f1C;
        state->f08 = third;
        state->f00 = 0.0f;
        state->f20 = *f18;
    }
    func_L01_00516098(object);
}



void func_L05_004C19F8(Object *object)
{
    initialize(object, &D_L05_00221FD8, D_L05_00221FF8, D_L05_00221FF0, D_L05_00221FE8, &D_L05_00221FDC, &D_L05_00221FE0);
}
