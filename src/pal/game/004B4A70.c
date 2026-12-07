#include "common.h"
#include "pal/menu_context.h"
#include "pal/menu_flow.h"
#include "pal/global_002215D0.h"

extern u32 D_0021F3D4;

extern f32 func_004757E0(f32 *value, f32 target, f32 fraction, f32 minimum);
extern void func_00497980(s32 sound);
extern s32 func_005052D0(s32 handle, f32 x, f32 y);
extern s32 func_005055E8(s32 handle, f32 *x, f32 *y);
extern s32 func_0048ADB0(void *manager, u32 id, f32 duration);
extern s32 func_0048A230(s32 unused, s32 id, s32 *out);
extern void func_00497EB8(s32 arg0, s32 arg1);

/* Slide items 7, 15 and 1 to their targets; once none moved and the request check returns 0, advance the menu state. */
void func_004B4A70(void)
{
    f32 x;
    f32 y;
    s32 busy = 0;

    if (D_003097A8.started == 0) {
        D_003097A8.started = 1;
        func_00497980(0x2D);
        func_0048ADB0(&D_002215D0__pal, D_0021F3D4, 0.5f);
    }
    func_005055E8(func_004A1A60(&D_L00_002228D8, 7), &x, &y);
    if (func_004757E0(&x, -0.5f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        func_005052D0(func_004A1A60(&D_L00_002228D8, 7), x, y);
    }
    func_005055E8(func_004A1A60(&D_L00_002228D8, 0xF), &x, &y);
    if (func_004757E0(&x, 1.35f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        func_005052D0(func_004A1A60(&D_L00_002228D8, 0xF), x, y);
    }
    func_005055E8(func_004A1A60(&D_L00_002228D8, 1), &x, &y);
    if (func_004757E0(&y, 0.7f, 0.3f, 0.01f) != 0.0f) {
        busy = 1;
        func_005052D0(func_004A1A60(&D_L00_002228D8, 1), x, y);
    }
    if (func_0048A230((s32)&D_002215D0__pal, D_0021F3D4, NULL) != 0) {
        busy = 1;
    }
    if (busy == 0) {
        D_003097A8.started = 0;
        D_003097A8.state++;
        func_00497EB8(0, 0);
    }
}
