/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebRenderer WebRenderer;
typedef struct {
    char _p0[0x28];
    void (*draw_checkbox)(WebRenderer *, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, char *, s32, s32, s32, s32);
} WebRendererMethods;
struct WebRenderer { WebRendererMethods *vt; };
typedef struct {
    s32 node;
    s32 f4;
    s32 is_highlighted;
    char _pC[0xC];
    f32 x;
    f32 y;
    f32 f20;
    f32 width;
    f32 height;
    s32 line_color;
    s32 fill_color;
    char _p34[0x4C];
    WebRenderer **context;
    char _p84[0x1C];
    s32 style_class;
    char _pA4[0x10];
    s32 font_size;
    s32 is_checked;
    char label[0xC8];
    s32 text_color;
    s32 highlight_color;
} CheckboxInputTag;
extern void assert_fail(void *, s32);
extern s32 libc_strlen(char *);
extern char str_checkbox_input_tag_cpp[];
/* Draws a checkbox with its label, using the highlight color when it is highlighted. */
void checkbox_input_tag_draw(CheckboxInputTag *tag) {
    WebRenderer *drawer;
    s32 color;
    drawer = *tag->context;
    if (drawer == NULL) {
        assert_fail(str_checkbox_input_tag_cpp, 0x9C);
    }
    if (tag->node == 0) {
        assert_fail(str_checkbox_input_tag_cpp, 0x9D);
    }
    color = tag->is_highlighted ? tag->highlight_color : tag->text_color;
    drawer->vt->draw_checkbox(drawer, tag->f4, color, tag->x, tag->y, tag->f20, tag->width, tag->height, tag->line_color, tag->fill_color,
               tag->is_highlighted, tag->is_checked, tag->label, libc_strlen(tag->label), tag->font_size, 0, tag->style_class);
}
