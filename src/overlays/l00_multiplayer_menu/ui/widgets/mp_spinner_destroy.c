#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_spinner_vtable[];
s32 mp_widget_destroy();

/* Restores the spinner vtable and runs the base widget destructor. */
s64 mp_spinner_destroy(char * spinner) {
    *(s32 *)(spinner+88) = (s32)mp_spinner_vtable;
    return mp_widget_destroy(spinner);
}
