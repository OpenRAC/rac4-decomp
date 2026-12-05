/* PAL SCES_532.85 near miss. BYTES 38/220 (16 words differ).
 * Differing instruction offsets include 0x4, 0x8, 0xC, 0x10 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_004B34D8 nonmatching/pal/game/func_004B34D8.c --diff
 */
#include "pal/menu_context.h"
#include "pal/menu_flow.h"

extern f32 func_004757E0(f32 *value, f32 target, f32 fraction, f32 minimum);
extern s32 func_00504238(s32 handle, f32 x, f32 y);
extern s32 func_00504550(s32 handle, f32 *x, f32 *y);

/* Slide item 7's Y toward 0.23 while gate is set, then clear started and advance. */
void func_004B34D8(void) {
    f32 x;
    f32 y;

    if (D_003097A8.gate != 0) {
        func_00504550(func_004A1A60(&D_L00_002228D8, 7), &x, &y);
        if (func_004757E0(&y, 0.22999999f, 0.3f, 0.01f) != 0.0f) {
            func_00504238(func_004A1A60(&D_L00_002228D8, 7), x, y);
            return;
        }
    }
    D_003097A8.started = 0;
    D_003097A8.state++;
}
