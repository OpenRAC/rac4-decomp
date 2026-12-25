#include "common.h"
#include "names/level_00.h"

extern u8 mp_image_widget_vtable[];
s32 func_L00_00710750();
s32 func_L00_00712130();

/* Constructs a base widget, switches it to the image widget vtable and initializes it; returns
   the widget. */
s64 func_L00_007120B8(char *widget, s32 desc) {
    func_L00_00710750(widget);
    *(s32 *)(widget + 88) = (s32)mp_image_widget_vtable;
    func_L00_00712130(widget, desc);
    return (s32)widget;
}
