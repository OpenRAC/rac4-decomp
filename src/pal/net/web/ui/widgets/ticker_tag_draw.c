/* cflags: @ee296 -O2 -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Obj Obj;
typedef struct TickerTag TickerTag;
typedef struct UiRendererVtable {
    char _p0[0x2C];
    void (*draw_ticker_text)(Obj *, s32, f32, f32, f32, f32, s32, char *, s32, s32, s32, s32);
} UiRendererVtable;
struct Obj {
    UiRendererVtable *vt;
};

typedef void (*DrawFn)(Obj *, s32, f32, f32, f32, f32, s32, char *, s32, s32, s32, s32);

typedef struct TickerTagVtable {
    char _p0[0x20];
    s32 (*f20)(TickerTag *);
} TickerTagVtable;

struct TickerTag {
    s32 element;
    s32 widget_id;
    char _p8[0x10];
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
    s32 fA0;
    char _pA4[0xC];
    TickerTagVtable *vtable;
    s32 fB4;
    s32 fB8;
    f32 max_width;
    char *text;
    s32 fC4;
};

extern char str_ticker_tag_cpp[];
s32 libc_strlen(char *);
s32 web_text_truncate_to_width(Obj *, char *, s32, f32);
void assert_fail(char *, s32);

/* Checks the owner object and the tag, then hands the tag's text, colours and box to the owner's draw method. */
void ticker_tag_draw(TickerTag *arg0) {
    Obj *obj;
    s32 colour;
    s32 len;
    void *fn;
    void *m;

    obj = *arg0->context;
    if (obj == NULL) {
        assert_fail(str_ticker_tag_cpp, 0x61);
    }
    if (arg0->element == 0) {
        assert_fail(str_ticker_tag_cpp, 0x62);
    }
    if (arg0->text == NULL) {
        return;
    }
    fn = arg0->vtable;
    fn = ((TickerTagVtable *)fn)->f20;
    if (((s32 (*)(TickerTag *))fn)(arg0) != 0) {
        colour = arg0->fill_color;
    } else {
        colour = arg0->line_color;
    }
    len = libc_strlen(arg0->text);
    if (arg0->max_width > 0.0f) {
        len = web_text_truncate_to_width(obj, arg0->text, arg0->fB4, arg0->max_width);
    }
    m = obj->vt;
    m = ((UiRendererVtable *)m)->draw_ticker_text;
    ((DrawFn)m)(obj, arg0->widget_id, arg0->x, arg0->y, arg0->width, arg0->height,
                 arg0->fB4, arg0->text, len, colour, arg0->fC4, arg0->fA0);
}
