#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 font_get_scale_rounding(void);
extern void font_set_scale_rounding(s32 arg0);
extern void font_draw_string(f32, f32, f32, f32, u64, const void *, s32, s32, s32, u64, f32, f32);
extern void font_color_codes_on(void);
extern void font_color_codes_off(void);
extern void func_0050C368(void *, void *);
extern s32 ui_label_widget_has_draw_flags(u8 *arg0, u8 arg1);
extern f32 ui_text_scale_x;
extern f32 ui_text_scale_y;
extern f32 ui_screen_width;
extern f32 ui_screen_height;
extern f32 D_00220B00;

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    s32 f10;
    s32 f14;
} GuiRect;

typedef struct LabelWidget LabelWidget;
typedef struct {
    char _p0[0x28];
    void (*get_rect)(LabelWidget *, s32, GuiRect *, s32);
} GuiElementVtable;

struct LabelWidget {
    char _p0[0x8];
    GuiElementVtable *vtable;
    u32 flags;
    char _p10[0xC];
    f32 text_scale;
    char _p20[0x4];
    f32 shadow_offset_x;
    f32 shadow_offset_y;
    char _p2C[0x4];
    u32 color;
    u32 shadow_color;
    char _p38[0x14];
    void *text;
};

static inline u64 func_0050E470_bit(u64 x, s32 n) {
    return (x >> n) & 1;
}

/* Draws a label widget's text centered in its rectangle, first as an offset shadow when flag bit
   6 is set; alpha scales the opacity. */
void ui_label_widget_draw(LabelWidget *widget, s32 parent_rect, f32 alpha) {
    GuiRect r;
    f32 center_x;
    f32 center_y;
    f32 shadow_offset_x;
    f32 shadow_offset_y;
    u32 color;
    u8 old_rounding;

    if (widget->text != 0) {
        r.x0 = 0.0f;
        r.y0 = 0.0f;
        r.x1 = 1.0f;
        r.y1 = 1.0f;
        r.f10 = 0;
        r.f14 = 0;
        widget->vtable->get_rect(widget, parent_rect, &r, 1);
        func_0050C368(widget, &r);
        center_x = r.x0 + (r.x1 - r.x0) * 0.5f;
        center_y = r.y0 + (r.y1 - r.y0) * 0.5f;
        if (func_0050E470_bit(widget->flags, 6)) {
            shadow_offset_x = widget->shadow_offset_x;
            shadow_offset_y = widget->shadow_offset_y;
            font_color_codes_off();
            color = widget->shadow_color;
            if (alpha < 0.999f) {
                color = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
            }
            old_rounding = font_get_scale_rounding();
            font_set_scale_rounding(ui_label_widget_has_draw_flags((u8 *)widget, 2));
            font_draw_string((s32)((center_x + shadow_offset_x) * ui_screen_width),
                          (s32)((center_y + shadow_offset_y - D_00220B00 * widget->text_scale) * ui_screen_height),
                          widget->text_scale * ui_text_scale_x, widget->text_scale * ui_text_scale_y, color, widget->text, -1, 1, 0, 0, 0.0f, 0.0f);
            font_set_scale_rounding(old_rounding);
            font_color_codes_on();
        }
        color = widget->color;
        if (alpha < 0.999f) {
            color = (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
        }
        old_rounding = font_get_scale_rounding();
        font_set_scale_rounding(ui_label_widget_has_draw_flags((u8 *)widget, 2));
        font_draw_string((s32)(center_x * ui_screen_width),
                      (s32)((center_y - D_00220B00 * widget->text_scale) * ui_screen_height),
                      widget->text_scale * ui_text_scale_x, widget->text_scale * ui_text_scale_y, color, widget->text, -1, 1, 0, 0, 0.0f, 0.0f);
        font_set_scale_rounding(old_rounding);
        font_color_codes_on();
    }
}
