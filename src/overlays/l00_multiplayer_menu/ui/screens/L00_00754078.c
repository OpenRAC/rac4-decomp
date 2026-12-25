#include "common.h"
#include "names/levels.h"

extern u8 D_004BF548[];
s32 mp_screen_destroy();

/* Destructor of the profile menu page: restores the page's method table and runs the base page
   destructor. */
s64 func_L00_00754078(char * page) {
    *(s32 *)(page+88) = (s32)D_004BF548;
    return mp_screen_destroy(page);
}
