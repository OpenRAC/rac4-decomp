#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_list_box_vtable[];
s32 mp_widget_destroy();

/* Restores the list box vtable and runs the base widget destructor. */
s64 mp_list_box_destroy(char * list) {
    *(s32 *)(list+88) = (s32)mp_list_box_vtable;
    return mp_widget_destroy(list);
}
