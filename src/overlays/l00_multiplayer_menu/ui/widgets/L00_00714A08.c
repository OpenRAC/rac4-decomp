#include "common.h"
#include "names/level_00.h"

extern u8 mp_slider_vtable[];
s32 func_L00_00710750();
s32 func_L00_00714A80();

/* Constructs a base widget, switches it to the slider vtable and initializes it; returns the
   slider. */
s64 func_L00_00714A08(char *slider, s32 desc) {
    func_L00_00710750(slider);
    *(s32 *)(slider + 88) = (s32)mp_slider_vtable;
    func_L00_00714A80(slider, desc);
    return (s32)slider;
}
