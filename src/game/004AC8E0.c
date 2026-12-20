#include "common.h"

typedef struct Page {
    u8 pad0[0x10];
    f32 fade_progress;
    u8 pad14[0x118];
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;
    u8 pad13C[0x34];
} Page;

extern Page D_00308B80[];
extern s32 D_00221670;
extern s32 func_00505B20(void);
extern void func_00501730(s32 *, s32, f32);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00505118(s32, f32 *, f32 *, f32 *, f32 *);
extern void func_00504840(s32, f32, f32, f32, f32);
extern void func_00504238(s32, f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_00505410(s32, f32);

/* US port of the same project's PAL func_004AD740 (src/pal/game/004AD740.c). */
/* Lay out the frame corners around the widget and update the fade. */
void func_004AC8E0(void)
{
    s32 ctx = func_00505B20();
    f32 zero = 0.0f;
    f32 *left;
    f32 *top;
    f32 *right;
    f32 *bottom;
    s32 h;

    func_00501730(&D_00221670, -1, D_00308B80[ctx].fade_progress + D_00308B80[ctx].fade_progress);
    h = func_004A1A60(&D_00221670, 1);
    left = &D_00308B80[ctx].left;
    top = &D_00308B80[ctx].top;
    right = &D_00308B80[ctx].right;
    bottom = &D_00308B80[ctx].bottom;
    func_00505118(h, left, top, right, bottom);
    func_00504840(0x70001, *left, *top, *right, *bottom);
    func_00504238(0x70003, zero, zero);
    func_00504238(0x70004, *right - *left, zero);
    func_00504238(0x70005, zero, *bottom - *top);
    func_00504238(0x70006, *right - *left, *bottom - *top);
    func_00505410(0x70008, func_004756D0(0.85f, 0.375f, D_00308B80[ctx].fade_progress));
}
