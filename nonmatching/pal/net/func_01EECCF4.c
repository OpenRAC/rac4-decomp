/* cflags: -O2 -G0 -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss.
 * BYTES 10/68 (3 words differ). Dispatches with the supplied mode and depth 100000, omitting the third input
 * float. The vtable load, ra save and first float move are reordered.
 * The base vtable at 0016FDA0 and concrete L00 vtable at 004C1FC0 identify the method at +0x44. It takes two
 * packed colors, four rectangle floats, and depth. No relocations.
 * Run python3 tools/check_func.py --version pal func_01EECCF4
 * nonmatching/pal/net/func_01EECCF4.c --diff.
 */
#include "common.h"

typedef struct RenderObject RenderObject;
typedef void (*DrawRectMethod)(RenderObject *, s32, u32, u32, s32, s32, s32, s32,
                         f32, f32, f32, f32, f32);
typedef struct {
    u8 pad00[0x44];
    DrawRectMethod draw_rect;
} RenderMethods;

struct RenderObject {
    RenderMethods *methods;
};

/* Omit the third input float and draw at depth 100000. */
void func_01EECCF4(RenderObject *object, s32 mode, u32 first_color, u32 second_color, f32 x, f32 y, f32 unused, f32 width, f32 height)
{
    object->methods->draw_rect(object, mode, first_color, second_color, 1, 0, 0, 0, x, y, width, height, 100000.0f);
}
