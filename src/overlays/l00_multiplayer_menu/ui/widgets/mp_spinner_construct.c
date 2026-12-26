#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_spinner_vtable[];
s32 mp_widget_construct_base();
void mp_spinner_init();

/* Constructs a base widget, switches it to the spinner vtable and initializes it; returns the
   spinner. */
s64 mp_spinner_construct(char *spinner, s32 desc) {
    mp_widget_construct_base(spinner);
    *(s32 *)(spinner + 88) = (s32)mp_spinner_vtable;
    mp_spinner_init(spinner, desc);
    return (s32)spinner;
}
