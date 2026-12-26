#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_menu_manager_vtable[];
s32 mp_widget_destroy();

/* Restores the `mp_menu_manager_vtable` vtable and runs the base widget destructor. */
s64 mp_menu_manager_destroy(char * arg0) {
    *(s32 *)(arg0+88) = (s32)mp_menu_manager_vtable;
    return mp_widget_destroy(arg0);
}
