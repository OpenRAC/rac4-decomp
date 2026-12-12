/* cflags: -Os -G8 */
#include "common.h"
#include "pal/menu_context.h"
#include "pal/menu_flow.h"

extern f32 func_004760C0(f32 *value, f32 target, f32 fraction, f32 minimum);
extern s32 func_005052D0(s32 handle, f32 x, f32 y);
extern s32 func_005055E8(s32 handle, f32 *x, f32 *y);

/* Slide item 7's Y toward 0.23 while gate is set, then clear started and advance. */
void func_004B34D8(void)
{
    PalMenuFlow *flow = &D_003097A8;
    f32 x;
    f32 y;

    if (flow->gate == 0) {
        goto finish;
    }
    func_005055E8(func_004A1A60(&D_L00_002228D8, 7), &x, &y);
    if (func_004760C0(&y, 0.22999999f, 0.3f, 0.01f) == 0.0f) {
        goto finish;
    }
    func_005052D0(func_004A1A60(&D_L00_002228D8, 7), x, y);
    return;

finish:
    flow->started = 0;
    D_003097A8.state++;
}
