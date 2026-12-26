#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 player_picker_menu_vtable[];
s32 mp_screen_destroy();

/* Restores the screen's method table and runs the base screen destructor. */
s64 player_picker_menu_destroy(char * menu) {
    *(s32 *)(menu+88) = (s32)player_picker_menu_vtable;
    return mp_screen_destroy(menu);
}
