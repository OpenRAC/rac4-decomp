/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "names/pal/net.h"

/* The float argument order is inferred from the scrollbar calls. */
typedef struct ScrollDraw ScrollDraw;
typedef struct {
    u8 pad00[0x44];
    void (*draw_rect)(ScrollDraw *, void *, f32, f32, f32, f32, s32, s32, s32, s32, s32, f32, s32);
} WebDrawVtable;
struct ScrollDraw { const WebDrawVtable *ops; };

/* Draw the scrollbars and their active end buttons. */
void web_renderer_draw_scrollbars(ScrollDraw *draw, void *target, f32 x, f32 y, f32 unused, f32 width, f32 height, f32 vButton, f32 vLength, f32 vStart, f32 vVisible, f32 hLength, f32 hButton, f32 hStart, f32 hVisible)
{
    f32 right = x + width + 1.0f;
    f32 bottom, edge;
    u32 first, last;

    if (vStart >= 0.0f) {
        draw->ops->draw_rect(draw, target, right, y, vButton, vLength, 0xFF0000FF, -1, 1, 0, 0, 100000.0f, 0);
        first = 0xFF7F7F7F;
        last = first;
        if (vVisible < 1.0f) {
            if (vStart > 0.0f)
                first = 0xFFFF0000;
            if (vStart + vVisible < 0.99f)
                last = 0xFFFF0000;
        }
        draw->ops->draw_rect(draw, target, right, y, vButton, vButton, -1, first, 1, 0, 0, 100000.0f, 0);
        edge = y + vLength;
        draw->ops->draw_rect(draw, target, right, edge - vButton, vButton, vButton, -1, last, 1, 0, 0, 100000.0f, 0);
    }
    bottom = y + height + 1.0f;
    if (hStart >= 0.0f) {
        draw->ops->draw_rect(draw, target, x, bottom, hLength, hButton, 0xFF0000FF, -1, 1, 0, 0, 100000.0f, 0);
        first = 0xFF7F7F7F;
        last = first;
        if (hVisible < 1.0f) {
            if (hStart > 0.0f)
                first = 0xFFFF0000;
            if (hStart + hVisible < 0.99f)
                last = 0xFFFF0000;
        }
        draw->ops->draw_rect(draw, target, x, bottom, hButton, hButton, -1, first, 1, 0, 0, 100000.0f, 0);
        draw->ops->draw_rect(draw, target, x + hLength - hButton, bottom, hButton, hButton, -1, last, 1, 0, 0, 100000.0f, 0);
    }
}
