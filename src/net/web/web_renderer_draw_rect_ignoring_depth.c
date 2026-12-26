/* cflags: @ee296 -Os -G0 @eeas */
#include "common.h"
#include "names/net.h"

typedef struct WebRenderer WebRenderer;
typedef void (*Type2)(WebRenderer *, s32, u32, u32, s32, s32, s32, s32,
                      f32, f32, f32, f32, f32);
typedef struct {
    u8 pad00[0x44];
    Type2 f44;
} Type3;

struct WebRenderer {
    Type3 *vtable;
};

/* Draws a rectangle with mode 1, zeros and depth 100000, dropping the third float. */
void web_renderer_draw_rect_ignoring_depth(WebRenderer *renderer, s32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8)
{
    renderer->vtable->f44(renderer, arg1, arg2, arg3, 1, 0, 0, 0, arg4, arg5, arg7, arg8, 100000.0f);
}
