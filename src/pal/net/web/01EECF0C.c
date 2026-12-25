/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"
#include "core_string.h"
#include "pal/net_draw.h"
#include "names/pal/core.h"

typedef struct { char text[24]; } Text24;
extern const char D_0019C050[];
extern const Text24 D_0019C058;
extern const char D_0019C070[];

/* Center the unsupported-image message in the fallback panel. */
void func_01EECF0C__pal(NetDraw *draw, void *target, s32 unused, s32 x, s32 y, s32 w, s32 h)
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
    draw->ops->fC(draw, target, left, top, -0x100, D_0019C050,
                  left + width, top + height, depth, 2.0f);
    message = D_0019C058;
    length = libc_strlen(message.text);
    draw->ops->f10(draw, target, -1, message.text, length, 12, 1,
                   D_0019C070, left + (f32)(w / 2), top + (f32)(h / 2));
}
