#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_label_vtable[];
s32 mp_widget_destroy();

/* Restores the label vtable and runs the base widget destructor. */
s64 mp_label_destroy(char * label) {
    *(s32 *)(label+88) = (s32)mp_label_vtable;
    return mp_widget_destroy(label);
}
