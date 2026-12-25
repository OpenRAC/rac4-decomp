#include "common.h"
#include "names/levels.h"

extern u8 D_004BC558[];
s32 mp_screen_destroy();

/* Destructor of the network setup screen: restores its method table and runs the base screen
   destructor. */
s64 func_L00_00732870(char * menu) {
    *(s32 *)(menu+88) = (s32)D_004BC558;
    return mp_screen_destroy(menu);
}
