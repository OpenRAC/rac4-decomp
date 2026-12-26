/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct LineTag LineTag;
struct LineTag {
    s32 element;
    char _p4[0xAC];
    void *vtable;
};

s32 ui_read_float_attribute(s32, void *, void *);
s32 ui_read_color_attribute(s32, void *, void *);
s32 ui_read_string_attribute(s32, void *, void *);
void ui_widget_init(void *, s32, s32);
void line_tag_set_defaults(void *);
extern s32 line_tag_vtable[];
extern s32 str_end_x[];
extern s32 str_end_y[];
extern s32 str_thickness[];
extern s32 str_line_color_3[];
extern s32 str_class_4[];

/* Constructor of a widget class: builds the base widget, sets defaults and reads its attributes
   from the markup element. */
void line_tag_init(LineTag *widget, s32 arg1, s32 arg2) {
    ui_widget_init(widget, arg1, arg2);
    widget->vtable = line_tag_vtable;
    line_tag_set_defaults(widget);
    ui_read_float_attribute(widget->element, str_end_x, (void *)((u8 *)widget + 0xB4));
    ui_read_float_attribute(widget->element, str_end_y, (void *)((u8 *)widget + 0xB8));
    ui_read_float_attribute(widget->element, str_thickness, (void *)((u8 *)widget + 0xBC));
    ui_read_color_attribute(widget->element, str_line_color_3, (void *)((u8 *)widget + 0x2C));
    ui_read_string_attribute(widget->element, str_class_4, (void *)((u8 *)widget + 0xA0));
}
