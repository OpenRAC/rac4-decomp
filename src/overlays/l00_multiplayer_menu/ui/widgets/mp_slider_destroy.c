#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_slider_vtable[];
s32 mp_widget_destroy();

/* Restores the slider vtable and runs the base widget destructor. */
s64 mp_slider_destroy(char * slider) {
    *(s32 *)(slider+88) = (s32)mp_slider_vtable;
    return mp_widget_destroy(slider);
}
