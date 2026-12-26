#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_profile_menu_vtable[];
s32 mp_screen_destroy();

/* Destructor of the profile menu page: restores the page's method table and runs the base page
   destructor. */
s64 mp_profile_menu_destroy(char * page) {
    *(s32 *)(page+88) = (s32)mp_profile_menu_vtable;
    return mp_screen_destroy(page);
}
