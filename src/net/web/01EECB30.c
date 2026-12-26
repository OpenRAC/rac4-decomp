/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-G0 */
#include "common.h"

typedef struct Renderer Renderer;
typedef struct { char _p0[0x44]; s32 (*draw_rect)(Renderer *, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, f32); } WebDrawVtable;
struct Renderer { WebDrawVtable *vt; };

/* Draws a rectangle at depth 100000 and, when `a5` is set, a second one with the two colors
   swapped and a depth just above `x2`. */
void func_01EECB30(Renderer *renderer, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, f32 x0, f32 x1, f32 x2, f32 x3, f32 x4, f32 x5, f32 x6) {
    renderer->vt->draw_rect(renderer, a1, x0, x1, x3, x4 - 1.0f, a2, a3, 1, 0, 0, 0, 100000.0f);
    if (a5 != 0) {
        renderer->vt->draw_rect(renderer, a1, x5, x1, x6, x4 - 1.0f, a3, a2, 1, 0, 0, 0, x2 + 1.0f);
    }
}
