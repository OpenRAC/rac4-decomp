/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct TextRenderer TextRenderer;
typedef struct TextRendererVtable TextRendererVtable;

struct TextRendererVtable {
    char _p0[0xC];
    void (*draw_line)(TextRenderer *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
};

struct TextRenderer {
    TextRendererVtable *vtable;
};

typedef struct TextArea {
    char _p0[0x4];
    s32 widget_id;
    s32 focused;
    char _pC[0xC];
    f32 f18;
    char _p1C[0xE8];
    f32 cursor_x;
    f32 cursor_y;
    char _p10C[0x20];
    s32 text_color;
    char _p130[0x8];
    s32 highlight_text_color;
    char _p13C[0x28];
    f32 line_spacing;
    char _p168[0x8];
    f32 top_padding;
} TextArea;

/* Draws the text area's cursor when the third argument is set, in the highlight color if the tag
   is highlighted. */
void text_area_tag_draw_cursor(TextArea *tag, TextRenderer *drawer, s32 visible) {
    s32 color;
    f32 y;

    if (visible != 0) {
        if (tag->focused != 0) {
            color = tag->highlight_text_color;
        } else {
            color = tag->text_color;
        }
        y = tag->cursor_y + tag->top_padding;
        drawer->vtable->draw_line(drawer, tag->widget_id, color, 0, tag->cursor_x, y, tag->cursor_x, y + tag->line_spacing, tag->f18, 2.0f);
    }
}
