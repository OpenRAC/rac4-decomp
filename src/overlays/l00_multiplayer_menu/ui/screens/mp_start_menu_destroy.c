#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_start_menu_vtable[];
s32 mp_screen_destroy();

/* Destroys the start menu: restores its method table and runs the base menu destructor. */
s64 mp_start_menu_destroy(char * menu) {
    *(s32 *)(menu+88) = (s32)mp_start_menu_vtable;
    return mp_screen_destroy(menu);
}
