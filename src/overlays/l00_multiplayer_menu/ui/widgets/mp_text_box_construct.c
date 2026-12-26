#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_text_box_vtable[];
s32 mp_widget_construct_base();
s32 mp_text_box_init();

/* Constructs a base widget, switches it to the text box vtable and initializes it; returns the
   box. */
s64 mp_text_box_construct(char *box, s32 desc) {
    mp_widget_construct_base(box);
    *(s32 *)(box + 88) = (s32)mp_text_box_vtable;
    mp_text_box_init(box, desc);
    return (s32)box;
}
