/* cflags: -O2 -G0 -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss.
 * BYTES 19/72 (8 words differ). Dispatches with mode zero and depth 200000. Prologue and argument setup order
 * differ.
 * The base vtable at 0016FDA0 and concrete L00 vtable at 004C1FC0 identify the method at +0x44. It takes two
 * packed colors, four rectangle floats, and depth. No relocations.
 * Run python3 tools/check_func.py --version pal func_01EECC40
 * nonmatching/pal/net/func_01EECC40.c --diff.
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

/* Draw using the default mode and depth of 200000. */
void func_01EECC40(RenderObject *object, u32 first_color, u32 second_color, f32 x, f32 y, f32 width, f32 height)
{
    object->methods->draw_rect(object, 0, first_color, second_color, 1, 0, 0, 0, x, y, width, height, 200000.0f);
}
