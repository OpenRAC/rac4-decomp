/* cflags: @ee296 -O2 -G0 -fno-gcse -Wa,-mips4 */
#include "network_slot_queue.h"
#include "names/core.h"

typedef struct Obj Obj;
typedef struct ObjVt {
    char _p0[0x20];
    void (*f20)(Obj *, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, char *, s32, s32, s32, s32);
} ObjVt;
struct Obj {
    ObjVt *vt;
};

s32 libc_strlen(char *);
s32 func_01EEC4E8(Obj *, char *, s32, f32);
void func_01F06988(char *);

/* Draw method of the list widget: draws the current item's text with normal or focused colors,
   fitting it to a width when one is set. */
void func_01EF7830(NetworkSlotQueue *widget) {
    Obj *renderer;
    s32 length;
    s32 color;
    s32 second_color;
    s32 third_color;
    char *text;
    f32 max_width;

    renderer = *widget->f80;
    text = func_01EF7C5C(widget);
    widget->fC0 = text;
    func_01F06988(text);
    length = libc_strlen(widget->fC0);
    color = widget->fD8;
    second_color = widget->f2C;
    third_color = widget->f30;
    if (widget->f8 != 0) {
        color = widget->fDC;
        second_color = widget->fE0;
        third_color = widget->fE4;
    }
    max_width = widget->fBC;
    if (max_width > 0.0f) {
        length = func_01EEC4E8(renderer, widget->fC0, widget->fB4, max_width);
    }
    renderer->vt->f20(renderer, widget->f4, color, second_color, third_color,
                 widget->f18, widget->f1C, widget->f20, widget->f24, widget->f28,
                 widget->f8, widget->fC0, length, widget->fB4, widget->fB8, widget->fA0);
}
