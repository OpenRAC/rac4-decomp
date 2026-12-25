#include "common.h"
#include "names/levels.h"

extern u8 D_004BFCC8[];
s32 mp_screen_destroy();

/* Destructor of the game info page: restores its method table and runs the base page destructor. */
s64 func_L00_0075DC10(char * page) {
    *(s32 *)(page+88) = (s32)D_004BFCC8;
    return mp_screen_destroy(page);
}
