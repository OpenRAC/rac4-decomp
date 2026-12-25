/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0xC];
    char *fC;
    char *f10;
    s16 f14;
    s16 f16;
    u8 pad18[0xC];
    f32 f24;
    u8 pad28[0x14];
    f32 f3C;
    u16 f40;
    u8 pad42[0xE];
    u8 f50;
} Info;

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    f32 f20;
    u8 pad24[0x1C];
    Info *info;
    u8 dirty;
    u8 pad45[3];
    f32 f48;
    f32 f4C;
} Widget;

typedef struct {
    s16 y;
    s16 bottom;
    s16 x;
    s16 right;
    s16 x2;
    s16 y2;
    s16 outW;
    s16 outH;
    s16 lineHeight;
    s16 flags;
    s16 xFix;
    s16 yFix;
    s16 x3;
    s16 y3;
} TextBox;

extern void func_00454350(s32);
extern void func_00455E78(TextBox *, f32, f32, u64, char *, s32, u64);
extern s32 font_string_width_scaled(char *, s32, f32);
extern void font_draw_wrapped_list_forward(TextBox *, f32, u64, char *, s32, s32, void *, s32, u64, s32 *, s32 *);
extern void func_00501828(void);
extern s32 func_0050EF68(Widget *, s32);
extern f32 ui_text_scale_x;
extern f32 ui_text_scale_y;
extern f32 ui_screen_width[1];
extern f32 ui_screen_height[1];
extern u8 D_0021ECF4;
extern char D_003DA900[];

/* Measures part of a text in a box at the top left of the screen. */
static inline void measure_text(Widget *widget, char *text, s32 len, s32 extra, f32 px, f32 py, f32 w, f32 h, f32 line, f32 scale) {
    TextBox box;
    s32 first;
    s32 second;
    f32 top;
    f32 left;

    first = 0;
    second = 0;
    top = py * ui_screen_height[0];
    left = px * ui_screen_width[0];
    box.x = left;
    box.right = w * ui_screen_width[0];
    box.y = top;
    box.bottom = h * ui_screen_height[0];
    box.x2 = left;
    box.y2 = (s32)top * 2;
    box.outH = 0;
    box.outW = 0;
    box.flags = 4;
    box.yFix = (top - (s32)top) * 16.0f;
    box.xFix = (s32)left << 4;
    box.lineHeight = line * ui_screen_height[0];
    font_draw_wrapped_list_forward(&box, scale, 0xFF000000UL, text, len, 1, D_003DA900, extra, 0xFF000000UL, &first, &second);
    widget->f48 = box.outW;
    widget->f4C = box.outH;
    func_00501828();
}

/* Draws a text in a box and records its size in screen fractions. */
static inline void draw_text(Widget *widget, f32 px, f32 py, f32 w, f32 h, f32 line, char *text, f32 sx, f32 sy) {
    TextBox box;
    f32 top;
    f32 left;

    top = py * ui_screen_height[0];
    left = px * ui_screen_width[0];
    box.x = left;
    box.right = w * ui_screen_width[0];
    box.y = top;
    box.bottom = h * ui_screen_height[0];
    box.x2 = left;
    box.x3 = left;
    box.y3 = top;
    box.y2 = (s32)top * 2;
    box.outH = 0;
    box.outW = 0;
    box.flags = 0x14;
    box.yFix = (top - (s32)top) * 16.0f;
    box.xFix = (s32)left << 4;
    box.lineHeight = line * ui_screen_height[0];
    func_00455E78(&box, sx, sy, 0xFF000000UL, text, -1, 0xFF000000UL);
    {
        f32 wide = box.outW;
        f32 high = box.outH;
        widget->f48 = wide / ui_screen_width[0];
        widget->f4C = high / ui_screen_height[0];
    }
    func_00501828();
}

/* Redraws a changed text widget and records the size of the text it drew. */
void func_0050F080(Widget *widget) {
    f32 width;

    if (widget->dirty) {
        switch (widget->info->f50) {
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
        if (widget->info->f14 > 0) {
            measure_text(widget, widget->info->f10, widget->info->f14, widget->info->f16, 0.0f, 0.0f, widget->f1C, widget->f20, widget->info->f3C, widget->info->f24 * ui_text_scale_x);
        } else if (widget->info->f40 & 0x400) {
            char *text = widget->info->fC;
            f32 scale = widget->info->f24;

            if (text != 0 && scale != 0.0f) {
                width = (f32)font_string_width_scaled(text, -1, scale * ui_text_scale_x) / ui_screen_width[0];
            } else {
                width = 0.0f;
            }
            widget->f48 = width;
            widget->f4C = widget->info->f3C;
        } else {
            if (func_0050EF68(widget, 0x1000)) {
                D_0021ECF4 = 0;
            }
            draw_text(widget, 0.0f, 0.0f, widget->f1C, widget->f20, widget->info->f3C, widget->info->fC, widget->info->f24 * ui_text_scale_x, widget->info->f24 * ui_text_scale_y);
            D_0021ECF4 = 1;
        }
        widget->dirty = 0;
    }
}
