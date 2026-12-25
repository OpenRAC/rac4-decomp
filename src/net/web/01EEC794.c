/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Renderer Renderer;
typedef struct { char _p0[0x44]; s32 (*f44)(Renderer *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32); } Vt;
struct Renderer { Vt *vt; };
/* Calls the drawing interface's rectangle method (slot 0x44) with mode 1 and its float arguments
   reordered. */
s32 func_01EEC794(Renderer *renderer, s32 a1, s32 a2, s32 a3, s32 a4, f32 x0, f32 x1, f32 x2, f32 x3, f32 x4) {
    return renderer->vt->f44(renderer, a1, a2, a3, 1, 0, 0, a4, x0, x1, x3, x4, x2);
}
