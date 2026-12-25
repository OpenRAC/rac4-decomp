#include "common.h"
#include "names/levels.h"

extern u8 D_004BE7D0[];
s32 mp_screen_destroy();

/* Destroys the start menu: restores its method table and runs the base menu destructor. */
s64 func_L00_0074A280(char * menu) {
    *(s32 *)(menu+88) = (s32)D_004BE7D0;
    return mp_screen_destroy(menu);
}
