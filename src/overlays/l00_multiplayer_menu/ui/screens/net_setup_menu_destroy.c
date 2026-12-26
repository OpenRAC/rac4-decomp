#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 net_setup_menu_vtable[];
s32 mp_screen_destroy();

/* Destructor of the network setup screen: restores its method table and runs the base screen
   destructor. */
s64 net_setup_menu_destroy(char * menu) {
    *(s32 *)(menu+88) = (s32)net_setup_menu_vtable;
    return mp_screen_destroy(menu);
}
