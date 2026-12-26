#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_staging_vtable[];
s32 mp_screen_destroy();

/* Destroys the staging screen: restores its vtable and runs the menu base destructor. */
s64 mp_staging_destroy(char * screen) {
    *(s32 *)(screen+88) = (s32)mp_staging_vtable;
    return mp_screen_destroy(screen);
}
