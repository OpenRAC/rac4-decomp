/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/levels.h"
extern s32 mp_text_is_hidden(s32 arg0);

typedef void (*DrawBox)(void *, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
typedef void (*DrawText)(void *, s32, f32, f32, s32, s32, s32, s32, s32, s32);

void mp_font_draw_centered_boxed_string(void **self, s32 b, s32 c, s32 d, f32 x, f32 y, f32 z, f32 w, f32 h, s32 e, s32 unused, s32 f, s32 g, s32 i, s32 j, s32 clip) STACK_ARGS;

/* Draws a box behind a label and then the label, unless the clip test hides it. */
void mp_font_draw_centered_boxed_string(void **self, s32 b, s32 c, s32 d, f32 x, f32 y, f32 z, f32 w, f32 h, s32 e, s32 unused, s32 f, s32 g, s32 i, s32 j, s32 clip)
{
    if (mp_text_is_hidden(clip) != 0) {
        return;
    }
    ((DrawBox)((void **)*self)[0x44 / 4])(self, b, c, d, x, y - h * 0.5f, w, h, z, 1, 1, 0, clip);
    ((DrawText)((void **)*self)[0x10 / 4])(self, b, x + w * 0.5f, y, e, f, g, i, 1, clip);
}
