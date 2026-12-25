#include "common.h"
#include "names/levels.h"

extern u8 D_004BB440[];
s32 mp_screen_destroy();

/* Restores the invitation screen's table pointer and runs the base screen destructor. */
s64 func_L00_00726200(char * screen) {
    *(s32 *)(screen+88) = (s32)D_004BB440;
    return mp_screen_destroy(screen);
}
