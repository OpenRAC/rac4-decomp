/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TextBox TextBox;
typedef struct Display Display;

typedef struct {
    u8 pad00[0xC];
    void (*draw)(Display *, s32, f32, f32, f32, f32, f32, f32, s32, s32);
    u8 pad10[4];
    f32 (*metric)(Display *, s32, char *, s32);
} DisplayMethods;

struct Display {
    DisplayMethods *methods;
};

typedef struct {
    u8 pad00[0x7C];
    f32 (*measure)(TextBox *, s32, s32);
} TextBoxMethods;

struct TextBox {
    u8 pad00[4];
    s32 f4;
    s32 is_highlighted;
    u8 pad0C[0xC];
    f32 x;
    f32 y;
    u8 pad20[8];
    f32 height;
    u8 pad2C[0x84];
    TextBoxMethods *methods;
    u8 padB4[0x20C];
    s32 cursor_position;
    s32 font_size;
    s32 f2C8;
    u8 pad2CC[0x10];
    s32 f2DC;
    u8 pad2E0[0x21C];
    s32 text_color;
    u8 pad500[8];
    s32 highlight_text_color;
};

extern char text_input_cursor_glyph[];

/* Draws the text input's cursor after the visible text when the third argument is set. */
void text_input_tag_draw_cursor(TextBox *tag, Display *drawer, s32 visible) {
    if (visible != 0) {
        f32 x = tag->x + tag->methods->measure(tag, tag->f2DC, tag->cursor_position);
        s32 style;
        f32 y, end, extra;
        f32 base, height;
        DisplayMethods *methods;
        s32 mode = tag->f2C8;
        if (tag->is_highlighted)
            style = tag->highlight_text_color;
        else
            style = tag->text_color;
        base = tag->y;
        height = tag->height;

        methods = drawer->methods;
        if (mode == -1) {
            height -= 2.0f;
            y = base + 4.0f;
            end = base + height;
            x += 6.0f;
            extra = 3.0f;
        } else {
            height -= 4.0f;
            y = base - height * 0.5f;
            end = y + height;
            extra = methods->metric(drawer, tag->font_size, text_input_cursor_glyph, 1) * 0.75f;
        }
        drawer->methods->draw(drawer, tag->f4, x, y, x, end, tag->x, extra, style, 0);
    }
}
