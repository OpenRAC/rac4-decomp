/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-G0 */
#include "common.h"

typedef s32 (*VFn)(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Draws a rectangle with mode 1, no texture and depth 200000. */
s32 func_01EECC40(void *renderer, s32 a1, s32 a2, f32 f0, f32 f1, f32 f2, f32 f3)
{
    VFn *vt = *(VFn **)renderer;
    return vt[0x11](renderer, 0, a1, a2, 1, 0, 0, 0, f0, f1, f2, f3, 200000.0f);
}
