#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Widget {
    u8 pad0[0x1C];
    f32 scale;
    f32 height;
    u8 pad24[0x28];
    char *text;
    u8 pad50[0x14];
    s32 style;
} Widget;

u8 D_00220B64 = 1;
extern u8 D_00220B65;
extern s32 current_level;
extern f32 ui_text_scale_x;
extern struct { f32 v; } ui_text_scale_y;
extern f32 ui_screen_width;
extern struct { f32 v; } D_00220AFC;

extern void func_00454350(s32 font);
extern u8 font_get_scale_rounding(void);
extern s32 func_0050E420(u8 *arg0, u8 arg1);
extern void font_set_scale_rounding(s32 arg0);
extern s32 font_string_width_scaled(char *text, s32 length, f32 scale);
extern void gui_element_compute_rect(Widget *widget, f32 *pos, void *draw, s32 flag);

static inline f32 fit_scaled(char *text, f32 scale)
{
    if (text != 0 && scale != 0.0f) {
        return font_string_width_scaled(text, -1, scale * ui_text_scale_x) / ui_screen_width;
    }
    return 0.0f;
}

static inline f32 line_height(f32 height)
{
    return D_00220AFC.v * ui_text_scale_y.v * height;
}

/* The width of a text at scale 1, or 0 without one. */
static inline f32 fit(char *t) { return t != 0 ? font_string_width_scaled(t, -1, ui_text_scale_x) / ui_screen_width : 0.0f; }
/* Computes a label widget's rectangle with its width and height temporarily set from the size of
   its text (zero without text), then restores them. */
void func_0050E7E0(Widget *widget, f32 *parent_rect, void *out_rect, s32 apply_alignment)
{
    f32 scale = widget->scale;
    f32 height = widget->height;
    u8 old_rounding;

    if (widget->text == 0) {
        widget->scale = 0.0f;
        widget->height = 0.0f;
    } else {
        switch (widget->style) {
        case 1:
            func_00454350(1);
            break;
        case 2:
            func_00454350(0);
            break;
        case 0:
        default:
            func_00454350(0);
            break;
        }
        if (D_00220B64 != 0 && (D_00220B65 == 0 || current_level == 0)) {
            old_rounding = font_get_scale_rounding();
            font_set_scale_rounding(func_0050E420((u8 *)widget, 2));
            widget->scale = fit_scaled(widget->text, scale);
            widget->height = line_height(height);
            font_set_scale_rounding(old_rounding);
        } else {
widget->scale = fit(widget->text) * scale;
            widget->height = line_height(scale);
        }
    }
    gui_element_compute_rect(widget, parent_rect, out_rect, apply_alignment);
    widget->scale = scale;
    widget->height = height;
}
