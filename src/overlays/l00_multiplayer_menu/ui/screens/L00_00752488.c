#include "common.h"
#include "names/levels.h"

extern u8 D_004BF288[];
s32 mp_screen_destroy();

/* Destroys the profile editor screen: restores its vtable and runs the menu base destructor. */
s64 func_L00_00752488(char * screen) {
    *(s32 *)(screen+88) = (s32)D_004BF288;
    return mp_screen_destroy(screen);
}
