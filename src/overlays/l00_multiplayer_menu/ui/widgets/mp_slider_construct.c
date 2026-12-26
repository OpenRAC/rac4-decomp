#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_slider_vtable[];
s32 mp_widget_construct_base();
s32 mp_slider_init();

/* Constructs a base widget, switches it to the slider vtable and initializes it; returns the
   slider. */
s64 mp_slider_construct(char *slider, s32 desc) {
    mp_widget_construct_base(slider);
    *(s32 *)(slider + 88) = (s32)mp_slider_vtable;
    mp_slider_init(slider, desc);
    return (s32)slider;
}
