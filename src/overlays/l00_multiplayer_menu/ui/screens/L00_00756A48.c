#include "common.h"
#include "names/levels.h"

extern u8 D_004BF7B0[];
s32 mp_screen_destroy();

/* Destructor of the players page: restores its method table and runs the base page destructor. */
s64 func_L00_00756A48(char * page) {
    *(s32 *)(page+88) = (s32)D_004BF7B0;
    return mp_screen_destroy(page);
}
