#include "common.h"
#include "names/levels.h"

extern u8 D_004BCDD0[];
s32 mp_screen_destroy();

/* Restores the screen's method table and runs the base screen destructor. */
s64 func_L00_00739608(char * menu) {
    *(s32 *)(menu+88) = (s32)D_004BCDD0;
    return mp_screen_destroy(menu);
}
