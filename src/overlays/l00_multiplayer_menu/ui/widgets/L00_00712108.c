#include "common.h"
#include "names/level_00.h"

extern u8 mp_image_widget_vtable[];
s32 func_L00_007107C0();

/* Restores the image widget vtable and runs the base widget destructor. */
s64 func_L00_00712108(char * widget) {
    *(s32 *)(widget+88) = (s32)mp_image_widget_vtable;
    return func_L00_007107C0(widget);
}
