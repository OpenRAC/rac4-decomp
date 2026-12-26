#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_eight_toggle_screen_vtable[];
s32 mp_screen_destroy();

/* Restores this screen's method table `mp_eight_toggle_screen_vtable` and runs the shared menu destructor. */
s64 mp_eight_toggle_screen_destruct(char * menu) {
    *(s32 *)(menu+88) = (s32)mp_eight_toggle_screen_vtable;
    return mp_screen_destroy(menu);
}
