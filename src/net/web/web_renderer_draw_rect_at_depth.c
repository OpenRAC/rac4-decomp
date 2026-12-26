/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Renderer Renderer;
typedef struct { char _p0[0x44]; s32 (*draw_rect)(Renderer *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32); } WebDrawVtable;
struct Renderer { WebDrawVtable *vt; };
/* Calls the drawing interface's rectangle method (slot 0x44) with mode 1 and its float arguments
   reordered. */
s32 web_renderer_draw_rect_at_depth(Renderer *renderer, s32 a1, s32 a2, s32 a3, s32 a4, f32 x0, f32 x1, f32 x2, f32 x3, f32 x4) {
    return renderer->vt->draw_rect(renderer, a1, a2, a3, 1, 0, 0, a4, x0, x1, x3, x4, x2);
}
