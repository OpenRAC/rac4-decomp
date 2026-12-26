/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "pal/net_draw.h"
#include "names/pal/net.h"

// Draws a panel and colors the scrollbar endpoints from the visible range.
void web_renderer_draw_text_panel(NetDraw *draw, void *target, u32 color, u32 fill, s32 unused, const char *label, f32 x, f32 y, f32 unused_f, f32 w, f32 h, f32 start, f32 visible)
{
    f32 right;
    f32 bottom = y + h;
    f32 depth;
    f32 button = 15.0f;
    u32 upper = 0xFF7F7F7F;
    u32 lower = upper;

    draw->ops->f44(draw, 0, x, y, w, h, color, fill, 100000.0f, 2, 0, 0, 0);
    right = x + w;
    draw->ops->fC(draw, 0, x, y, color, label, right, bottom, 10000.0f, 2.0f);
    draw->ops->f44(draw, 0, right, y, button, h, color, fill, 100000.0f, 2, 0, 0, 0);
    if (visible < 1.0f) {
        if (start > 0.0f) {
            upper = 0xFFFF0000;
        }
        if (start + visible < 0.99f) {
            lower = 0xFFFF0000;
        }
    }
    depth = 100000.0f;
    draw->ops->f44(draw, target, right, y, button, button, -1, upper, depth, 1, 0, 0, 0);
    draw->ops->f44(draw, target, right, bottom - button, button, button, -1, lower, depth, 1, 0, 0, 0);
}
