/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strlen(u8 *);
extern s32 web_text_truncate_to_width(void *arg0, u8 *arg1, s32 arg2, f32 arg3);
extern void assert_fail(char *arg0, s32 arg1);

extern u8 str_text_tag_cpp[];

typedef struct {
    s32 pad0[4];
    void (*draw_text)(void *, s32, s32, u8 *, s32, f32, f32, s32, s32, s32);
} TextRendererVtable;

typedef struct {
    TextRendererVtable *vtable;
} TextRenderer;

typedef struct {
    s32 element;
    s32 widget_id;
    s8 pad8[0x10];
    f32 x;
    f32 y;
    s8 pad20[0x60];
    TextRenderer **context;
    s8 pad84[0x1C];
    s32 fA0;
    s8 padA4[0x10];
    s32 fB4;
    s32 fB8;
    s32 fBC;
    f32 max_width;
    u8 text[4];
} TextTag;

/* Measures or truncates the text at arg0->fC4 and invokes the target object's vtable slot 0x10. */
void text_tag_draw(TextTag *arg0) {
    TextRenderer *obj;
    s32 v;
    s32 len;

    obj = *arg0->context;
    if (obj == NULL) {
        assert_fail((char *)str_text_tag_cpp, 0x99);
    }
    if (arg0->element == 0 || arg0->text == NULL) {
        assert_fail((char *)str_text_tag_cpp, 0x9A);
    }
    v = arg0->fBC;
    len = libc_strlen(arg0->text);
    if (arg0->max_width > 0.0f) {
        len = web_text_truncate_to_width(obj, arg0->text, arg0->fB4, arg0->max_width);
    }
    obj->vtable->draw_text(obj, arg0->widget_id, v, arg0->text, len, arg0->x, arg0->y, arg0->fB4, arg0->fB8, arg0->fA0);
}
