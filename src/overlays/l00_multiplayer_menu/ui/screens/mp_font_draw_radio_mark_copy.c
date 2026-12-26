/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern f32 mp_font_scale_x;
extern f32 mp_font_scale_y;
extern f32 mp_layout_to_pixel_x;
extern f32 mp_layout_to_pixel_y;
extern f32 mp_font_baseline_offset;
extern char mp_radio_selected_mark[];
extern char mp_radio_empty_mark[];

extern s32 mp_text_is_hidden(s32);
extern void font_draw_string(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);

typedef struct {
    f32 x0;
    f32 scale;
} MpFont;

void mp_font_draw_radio_mark_copy(MpFont *font, f32 x, f32 y, s32 arg3, u32 color, s32 a3, s32 t0, s32 flag, s32 t2, s32 t3, s32 len, s32 b, s32 c, s32 arg9) STACK_ARGS;

/* Draws one of the two strings `mp_radio_selected_mark` and `mp_radio_empty_mark`, chosen by flag, at a position scaled
   by the object's size. */
void mp_font_draw_radio_mark_copy(MpFont *font, f32 x, f32 y, s32 arg3, u32 color, s32 a3, s32 t0, s32 use_first, s32 t2, s32 t3, s32 len, s32 b, s32 c, s32 arg9)
{
    char *text;
    f32 scale;

    if (mp_text_is_hidden(arg9) != 0) {
        return;
    }
    text = use_first != 0 ? mp_radio_selected_mark : mp_radio_empty_mark;
    scale = font->scale;
    y *= scale;
    x *= scale;
    font_draw_string((f32)(s32)(x * mp_layout_to_pixel_x), (f32)(s32)((y - mp_font_baseline_offset) * mp_layout_to_pixel_y),
                  mp_font_scale_x, color, (s32)text, len, mp_font_scale_y, 1, 0, 0, 0.0f, 0.0f);
}
