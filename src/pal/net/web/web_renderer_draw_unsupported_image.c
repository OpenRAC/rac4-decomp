/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "core_string.h"
#include "pal/net_draw.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { char text[24]; } Text24;
extern const char str_line1[];
extern const Text24 str_image_tag_not_supported;
extern const char str_text1[];

/* Center the unsupported-image message in the fallback panel. */
void web_renderer_draw_unsupported_image(NetDraw *draw, void *target, s32 unused, s32 x, s32 y, s32 w, s32 h)
{
    f32 left = x;
    f32 top = y;
    f32 width = w;
    f32 height = h;
    f32 depth = 100000.0f;
    Text24 message;
    u32 length;

    draw->ops->f44(draw, target, left, top, width, height,
                   -0x100, -0x1000000, depth, 1, 0, 0, 0);
    draw->ops->fC(draw, target, left, top, -0x100, str_line1,
                  left + width, top + height, depth, 2.0f);
    message = str_image_tag_not_supported;
    length = libc_strlen(message.text);
    draw->ops->f10(draw, target, -1, message.text, length, 12, 1,
                   str_text1, left + (f32)(w / 2), top + (f32)(h / 2));
}
