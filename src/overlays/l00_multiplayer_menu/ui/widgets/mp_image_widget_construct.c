#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_image_widget_vtable[];
s32 mp_widget_construct_base();
s32 mp_image_widget_init();

/* Constructs a base widget, switches it to the image widget vtable and initializes it; returns
   the widget. */
s64 mp_image_widget_construct(char *widget, s32 desc) {
    mp_widget_construct_base(widget);
    *(s32 *)(widget + 88) = (s32)mp_image_widget_vtable;
    mp_image_widget_init(widget, desc);
    return (s32)widget;
}
