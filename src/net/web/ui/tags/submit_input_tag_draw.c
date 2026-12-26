/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Obj Obj;
typedef struct TextRendererVtable {
    char _p0[0x1C];
    void (*draw_button)(Obj *, s32, s32, s32, s32, f32, f32, f32, f32, f32,
                s32, char *, s32, s32, s32, s32, s32);
} TextRendererVtable;
struct Obj {
    TextRendererVtable *vt;
};

typedef struct UiWidgetVtable UiWidgetVtable;
struct UiWidgetVtable {
    char _p0[0x20];
    s32 (*accepts_input)(void *);
};

typedef struct SubmitInputTag SubmitInputTag;
struct SubmitInputTag {
    s32 element;
    s32 widget_id;
    s32 focused;
    char _pC[0xC];
    f32 x;
    f32 y;
    f32 f20;
    f32 width;
    f32 height;
    s32 line_color;
    s32 fill_color;
    char _p34[0x4C];
    Obj **context;
    char _p84[0x1C];
    s32 style_class;
    char _pA4[0xC];
    UiWidgetVtable *vtable;
    s32 font_size;
    s32 alignment;
    char _pBC[0x80];
    f32 max_width;
    char _p140[0x4];
    s32 text_color;
    s32 highlight_fill_color;
    s32 highlight_line_color;
    s32 highlight_text_color;
};

extern s32 str_submit_input_tag_cpp[];
extern s32 libc_strlen(u8 *);
extern s32 web_text_truncate_to_width(Obj *, char *, s32, f32);
extern void assert_fail(char *, s32);

/* Draws the widget's text at +0xBC, shrunk to fit the width at +0x13C, using one of two color
   sets depending on the widget's focus test. */
void submit_input_tag_draw(SubmitInputTag *arg0) {
    Obj *obj;
    char *buf;
    s32 len;
    f32 f;
    s32 a2;
    s32 a3;
    s32 a4;

    obj = *arg0->context;
    buf = (char *)arg0 + 0xBC;
    if (obj == 0) {
        assert_fail((char *)str_submit_input_tag_cpp, 0x80);
    }
    if (arg0->element == 0) {
        assert_fail((char *)str_submit_input_tag_cpp, 0x81);
    }
    len = libc_strlen((u8 *)buf);
    f = arg0->max_width;
    if (f > 0.0f) {
        len = web_text_truncate_to_width(obj, buf, arg0->font_size, f);
    }
    if (arg0->vtable->accepts_input(arg0) != 0) {
        a3 = arg0->highlight_fill_color;
        a2 = arg0->highlight_line_color;
        a4 = arg0->highlight_text_color;
    } else {
        a3 = arg0->fill_color;
        a2 = arg0->line_color;
        a4 = arg0->text_color;
    }
    obj->vt->draw_button(obj, arg0->widget_id, a2, a3, a4,
                 arg0->x, arg0->y, arg0->f20, arg0->width, arg0->height,
                 arg0->focused, buf, len,
                 arg0->font_size, arg0->alignment, arg0->style_class, 1);
}
