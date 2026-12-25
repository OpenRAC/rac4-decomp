#include "common.h"
#include "names/levels.h"

extern u8 D_004BE090[];
s32 mp_screen_destroy();

/* Destroys the player join screen: restores its method table and runs the base menu destructor. */
s64 func_L00_00747118(char * menu) {
    *(s32 *)(menu+88) = (s32)D_004BE090;
    return mp_screen_destroy(menu);
}
