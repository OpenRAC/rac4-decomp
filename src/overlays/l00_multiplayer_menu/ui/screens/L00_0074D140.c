#include "common.h"
#include "names/levels.h"

extern u8 D_004BED90[];
s32 mp_screen_destroy();

/* Destroys the staging screen: restores its vtable and runs the menu base destructor. */
s64 func_L00_0074D140(char * screen) {
    *(s32 *)(screen+88) = (s32)D_004BED90;
    return mp_screen_destroy(screen);
}
