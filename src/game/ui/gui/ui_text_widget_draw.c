/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    s32 f10;
    s32 f14;
} Rect;

typedef struct {
    s16 y0;
    s16 y1;
    s16 x0;
    s16 x1;
    s16 tx;
    s16 ty;
    s16 w;
    s16 h;
    s16 lineHeight;
    s16 flags;
    s16 dx;
    s16 dy;
    s16 shadowX;
    s16 shadowY;
} TextBox;

typedef struct {
    u8 pad0[0xC];
    char *text;
    char *partial_text;
    s16 partial_length;
    s16 f16;
    u8 pad18[0x24 - 0x18];
    f32 scale;
    f32 end_x;
    f32 end_y;
    u32 f30;
    f32 scroll_x;
    f32 scroll_y;
    f32 line_height;
    u16 flags;
    u8 pad42[0x50 - 0x42];
    u8 font;
} TextSettings;

typedef struct TextWidget TextWidget;

typedef struct {
    u8 pad0[0x28];
    void (*get_rect)(TextWidget *, s32, Rect *, s32);
} GuiElementVtable;

struct TextWidget {
    u8 pad0[8];
    GuiElementVtable *vtable;
    u32 flags;
    u8 pad10[0x24 - 0x10];
    f32 shadow_offset_x;
    f32 shadow_offset_y;
    u8 pad2C[4];
    u32 color;
    u32 shadow_color;
    u8 pad38[0x40 - 0x38];
    TextSettings *info;
    u8 f44;
    u8 pad45[3];
    f32 text_width;
    f32 f4C;
};

extern u8 font_wrap_keep_width;
extern f32 ui_text_scale_x;
extern f32 ui_text_scale_y;
extern f32 gui_screen_offset_x;
extern f32 gui_screen_offset_y;
extern f32 ui_screen_width;
extern f32 ui_screen_height;
extern f32 D_00220B00;
extern char D_003DA900[];

extern void font_select(s32);
extern u8 font_get_scale_rounding(void);
extern void font_set_scale_rounding(s32);
extern void font_draw_string(f32, f32, f32, f32, u64, const void *, s32, s32, s32, u64, f32, f32);
extern void font_draw_wrapped_text(TextBox *, f32, f32, u64, char *, s32, u64);
extern void font_color_codes_on(void);
extern void font_color_codes_off(void);
extern void font_draw_wrapped_list_forward(TextBox *, f32, u64, char *, s32, s32, void *, s32, u64, s32 *, s32 *);
extern void func_00501828(void);
extern void gui_clip_push(f32, f32, f32, f32);
extern void gui_clip_pop(void);
extern void func_0050C368(void *, void *);
extern s32 ui_text_widget_has_flags(TextWidget *, s32);

static inline u64 test_bit(u64 x, s32 n)
{
    return (x >> n) & 1;
}

static inline u32 fade(u32 color, f32 alpha)
{
    return (color & 0xFFFFFF) | ((s32)((f32)(color >> 24) * alpha) << 24);
}

/* Sets a rectangle to the whole screen. */
static inline void set_rect(Rect *r)
{
    r->x0 = 0.0f;
    r->y0 = 0.0f;
    r->x1 = 1.0f;
    r->y1 = 1.0f;
    r->f10 = 0;
    r->f14 = 0;
}

static inline f32 half_width(Rect *r)
{
    return (r->x1 - r->x0) * 0.5f;
}

static inline f32 half_height(Rect *r)
{
    return (r->y1 - r->y0) * 0.5f;
}

/* Draws part of a text in a box given in screen fractions and reports the size and the place where the text ended. */
static inline void draw_part(TextBox *box, f32 line, f32 y, f32 *width, f32 *endX, u64 color, s32 length, s32 extra, f32 left, f32 x, char *text, f32 top, u64 shadow, f32 right, f32 scrollX, f32 *height, f32 scrollY, f32 *endY, f32 bottom, f32 scale, s32 flags)
{
    s32 lastX;
    s32 lastY;
    f32 scroll;
    s32 whole;
    s32 rest;

    lastX = 0;
    lastY = 0;
    box->x0 = left * ui_screen_width;
    box->x1 = right * ui_screen_width;
    box->y0 = top * ui_screen_height;
    box->y1 = bottom * ui_screen_height;
    box->tx = x * ui_screen_width;
    if (flags & 2) {
        box->ty = (top + (bottom - top) * 0.5f) * ui_screen_height;
    } else {
        box->ty = y * ui_screen_height;
    }
    scroll = scrollY * ui_screen_height;
    whole = scroll;
    box->ty += whole;
    box->h = 0;
    box->w = 0;
    box->flags = flags;
    rest = (scroll - whole) * 16.0f;
    if (scrollX != 0.0f || scrollY != 0.0f) {
        box->flags = flags | 8;
    }
    box->dy = rest;
    box->dx = (s32)(scrollX * ui_screen_width) << 4;
    box->lineHeight = line * ui_screen_height;
    font_draw_wrapped_list_forward(box, scale * ui_text_scale_x, color, text, length, 1, D_003DA900, extra, shadow, &lastX, &lastY);
    *width = box->w;
    *height = box->h;
    *endX = (f32)lastX / ui_screen_width + gui_screen_offset_x;
    *endY = (f32)lastY / ui_screen_height + gui_screen_offset_y;
    func_00501828();
}

/* Draws a text in a box given in screen fractions and reports its size. */
static inline void draw_text(TextBox *box, f32 x, f32 *width, f32 left, s32 flags, f32 shadowX, f32 line, char *text, f32 top, f32 right, f32 *height, f32 y, u64 color, f32 bottom, f32 scrollX, f32 shadowY, f32 scrollY, u64 shadow, f32 scale)
{
    f32 scroll;
    s32 whole;
    s32 rest;

    box->x0 = left * ui_screen_width;
    box->x1 = right * ui_screen_width;
    box->y0 = top * ui_screen_height;
    box->y1 = bottom * ui_screen_height;
    box->tx = x * ui_screen_width;
    box->shadowX = shadowX * ui_screen_width;
    box->shadowY = shadowY * ui_screen_height;
    if (flags & 2) {
        box->ty = (top + (bottom - top) * 0.5f) * ui_screen_height;
    } else {
        box->ty = y * ui_screen_height;
    }
    scroll = scrollY * ui_screen_height;
    whole = scroll;
    box->ty += whole;
    box->h = 0;
    box->w = 0;
    box->flags = flags;
    rest = (scroll - whole) * 16.0f;
    if (scrollX != 0.0f || scrollY != 0.0f) {
        box->flags = flags | 8;
    }
    box->dy = rest;
    box->dx = (s32)(scrollX * ui_screen_width) << 4;
    box->lineHeight = line * ui_screen_height;
    box->flags |= 0x10;
    font_draw_wrapped_text(box, scale * ui_text_scale_x, scale * ui_text_scale_y, color, text, -1, shadow);
    *width = box->w / ui_screen_width;
    *height = box->h / ui_screen_height;
    func_00501828();
}

/* Draws a text widget in its rectangle, faded by alpha, with an offset shadow first when it has one: a part of its text, one plain line, or the whole text in a box. */
void ui_text_widget_draw(TextWidget *widget, s32 parent_rect, f32 alpha)
{
    Rect rect;
    TextBox box;
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    u32 color;
    u32 shadow;
    s32 flags;
    u8 old;

    if (widget->info->text == NULL && widget->info->partial_text == NULL) {
        return;
    }
    switch (widget->info->font) {
    case 1:
        font_select(1);
        break;
    case 2:
        font_select(0);
        break;
    case 0:
    default:
        font_select(0);
        break;
    }
    set_rect(&rect);
    widget->vtable->get_rect(widget, parent_rect, &rect, 1);
    func_0050C368(widget, &rect);
    flags = 0;
    x = rect.x0;
    y = rect.y0;
    if (widget->info->flags & 1) {
        flags = 1;
        x += half_width(&rect);
    }
    if (!(widget->info->flags & 2)) {
        flags |= 2;
        y += half_height(&rect);
    }
    shadow = widget->shadow_color;
    dx = widget->shadow_offset_x;
    dy = widget->shadow_offset_y;
    color = widget->color;
    if (alpha < 0.999f) {
        color = fade(color, alpha);
        shadow = fade(shadow, alpha);
    }
    if (widget->info->partial_length > 0) {
        if (test_bit(widget->flags, 6)) {
            TextSettings *info;

            font_color_codes_off();
            old = font_get_scale_rounding();
            font_set_scale_rounding(ui_text_widget_has_flags(widget, 0x800));
            info = widget->info;
            draw_part(&box, info->line_height, y + dy, &width, &info->end_x, shadow, info->partial_length, info->f16, rect.x0 + dx, x + dx, info->partial_text, rect.y0 + dy, shadow, rect.x1 + dx, info->scroll_x, &height, info->scroll_y, &info->end_y, rect.y1 + dy, info->scale, flags);
            font_set_scale_rounding(old);
            font_color_codes_on();
        }
        {
            TextSettings *info;

            old = font_get_scale_rounding();
            font_set_scale_rounding(ui_text_widget_has_flags(widget, 0x800));
            info = widget->info;
            draw_part(&box, info->line_height, y, &width, &info->end_x, color, info->partial_length, info->f16, rect.x0, x, info->partial_text, rect.y0, info->f30, rect.x1, info->scroll_x, &height, info->scroll_y, &info->end_y, rect.y1, info->scale, flags);
            font_set_scale_rounding(old);
        }
    } else if (widget->info->flags & 0x400) {
        gui_clip_push(rect.x0, rect.y0, rect.x1, rect.y1);
        x += widget->info->scroll_x + widget->text_width * 0.5f;
        y += widget->info->scroll_y;
        if (test_bit(widget->flags, 6)) {
            font_color_codes_off();
            old = font_get_scale_rounding();
            font_set_scale_rounding(ui_text_widget_has_flags(widget, 0x800));
            font_draw_string((s32)((x + dx) * ui_screen_width), (s32)((y + dy - D_00220B00 * widget->info->scale) * ui_screen_height), widget->info->scale * ui_text_scale_x, widget->info->scale * ui_text_scale_y, shadow, widget->info->text, -1, 1, 0, 0, 0.0f, 0.0f);
            font_set_scale_rounding(old);
            font_color_codes_on();
        }
        old = font_get_scale_rounding();
        font_set_scale_rounding(ui_text_widget_has_flags(widget, 0x800));
        font_draw_string((s32)(x * ui_screen_width), (s32)((y - D_00220B00 * widget->info->scale) * ui_screen_height), widget->info->scale * ui_text_scale_x, widget->info->scale * ui_text_scale_y, color, widget->info->text, -1, 1, 0, 0, 0.0f, 0.0f);
        font_set_scale_rounding(old);
        gui_clip_pop();
    } else {
        if (ui_text_widget_has_flags(widget, 0x1000)) {
            font_wrap_keep_width = 0;
        }
        gui_clip_push(rect.x0, rect.y0, rect.x1, rect.y1);
        if (test_bit(widget->flags, 6)) {
            font_color_codes_off();
            old = font_get_scale_rounding();
            font_set_scale_rounding(ui_text_widget_has_flags(widget, 0x800));
            draw_text(&box, x + dx, &width, rect.x0 + dx, flags, 0.0f, widget->info->line_height, widget->info->text, rect.y0 + dy, rect.x1 + dx, &height, y + dy, shadow, rect.y1 + dy, widget->info->scroll_x, 0.0f, widget->info->scroll_y, 0, widget->info->scale);
            font_set_scale_rounding(old);
            font_color_codes_on();
        }
        old = font_get_scale_rounding();
        font_set_scale_rounding(ui_text_widget_has_flags(widget, 0x800));
        draw_text(&box, x, &width, rect.x0, flags, dx, widget->info->line_height, widget->info->text, rect.y0, rect.x1, &height, y, color, rect.y1, widget->info->scroll_x, dy, widget->info->scroll_y, shadow, widget->info->scale);
        font_set_scale_rounding(old);
        gui_clip_pop();
        font_wrap_keep_width = 1;
    }
}
