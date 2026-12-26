/* cflags: @ee296 -O2 -G0 -fno-gcse -Wa,-mips4 */
#include "network_slot_queue.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj Obj;
typedef struct RendererVtable {
    char _p0[0x20];
    void (*f20)(Obj *, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, char *, s32, s32, s32, s32);
} RendererVtable;
struct Obj {
    RendererVtable *vt;
};

s32 libc_strlen(char *);
s32 web_text_truncate_to_width(Obj *, char *, s32, f32);
void html_decode_in_place(char *);

/* Draw method of the list widget: draws the current item's text with normal or focused colors,
   fitting it to a width when one is set. */
void select_tag_draw(NetworkSlotQueue *widget) {
    Obj *renderer;
    s32 length;
    s32 color;
    s32 second_color;
    s32 third_color;
    char *text;
    f32 max_width;

    renderer = *widget->renderer;
    text = select_tag_get_current_text(widget);
    widget->text = text;
    html_decode_in_place(text);
    length = libc_strlen(widget->text);
    color = widget->text_color;
    second_color = widget->second_color;
    third_color = widget->third_color;
    if (widget->focused != 0) {
        color = widget->focused_text_color;
        second_color = widget->focused_second_color;
        third_color = widget->focused_third_color;
    }
    max_width = widget->max_width;
    if (max_width > 0.0f) {
        length = web_text_truncate_to_width(renderer, widget->text, widget->fB4, max_width);
    }
    renderer->vt->f20(renderer, widget->f4, color, second_color, third_color,
                 widget->f18, widget->f1C, widget->f20, widget->f24, widget->f28,
                 widget->focused, widget->text, length, widget->fB4, widget->fB8, widget->fA0);
}
