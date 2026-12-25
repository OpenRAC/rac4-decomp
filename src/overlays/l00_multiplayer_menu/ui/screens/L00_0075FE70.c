#include "common.h"
#include "names/levels.h"

extern u8 D_004BFFB0[];
s32 mp_screen_destroy();

/* Restores this screen's method table D_004BFFB0 and runs the shared menu destructor. */
s64 func_L00_0075FE70(char * menu) {
    *(s32 *)(menu+88) = (s32)D_004BFFB0;
    return mp_screen_destroy(menu);
}
