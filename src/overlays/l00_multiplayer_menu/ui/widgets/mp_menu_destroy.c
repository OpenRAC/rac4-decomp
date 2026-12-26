#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_menu_vtable[];
s32 mp_widget_destroy();

/* Restores the menu vtable and runs the base widget destructor. */
s64 mp_menu_destroy(char * menu) {
    *(s32 *)(menu+88) = (s32)mp_menu_vtable;
    return mp_widget_destroy(menu);
}
