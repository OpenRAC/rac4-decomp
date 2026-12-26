/* cflags: @ee296 -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(const char *name, int code);
extern unsigned int str_line_tag_cpp[];

typedef struct {
    unsigned int element;
    unsigned int widget_id;
    unsigned char pad8[0x10];
    float x;
    float y;
    float unk20;
    unsigned char pad24[0x8];
    unsigned int line_color;
    unsigned char pad30[0x50];
    void **context;
    unsigned char pad84[0x1C];
    unsigned int style_class;
    unsigned char padA4[0x10];
    float end_x;
    float end_y;
    float thickness;
} LineTag;

typedef struct {
    void **vtable;
} Obj;

typedef void (*Fn)(void *self, unsigned int a1, float f12, float f13, float f14, float f15,
                   float f16, float f17, unsigned int a2, unsigned int a3);

/* Draw method: passes the widget's position, size, colors and value to a renderer method. */
void line_tag_draw(LineTag *widget) {
    Obj *renderer = *(Obj **)widget->context;

    if (renderer == 0) {
        assert_fail((const char *)str_line_tag_cpp, 0x41);
    }
    if (widget->element == 0) {
        assert_fail((const char *)str_line_tag_cpp, 0x42);
    }
    {
        unsigned int *vt = (unsigned int *)renderer->vtable;

        vt = (unsigned int *)vt[3];
        ((Fn)vt)(renderer, widget->widget_id, widget->x, widget->y,
                 widget->end_x, widget->end_y, widget->unk20, widget->thickness,
                 widget->line_color, widget->style_class);
    }
}
