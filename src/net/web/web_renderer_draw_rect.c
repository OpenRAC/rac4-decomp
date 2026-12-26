/* cflags: -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct RenderObject RenderObject;
typedef s32 (*DrawRectMethod)(RenderObject *, s32, u32, u32, s32, s32, s32, s32,
                         f32, f32, f32, f32, f32);

struct RenderObject {
    u8 *methods;
};

/* Draw using the supplied mode and depth of 100000. */
void web_renderer_draw_rect(RenderObject *object, s32 mode, u32 first_color, u32 second_color, f32 x, f32 y, f32 width, f32 height)
{
    u8 *p;

    p = object->methods;
    p = *(u8 **)(p + 0x44);
    ((DrawRectMethod)p)(object, mode, first_color, second_color, 1, 0, 0, 0, x, y, width, height, 100000.0f);
}
