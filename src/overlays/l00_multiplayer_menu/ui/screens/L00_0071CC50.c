#include "common.h"
#include "names/levels.h"

extern u8 D_004BA320[];
s32 mp_screen_destroy();

/* Destroys that screen through the base screen destructor. */
s64 func_L00_0071CC50(char * arg0) {
    *(s32 *)(arg0+88) = (s32)D_004BA320;
    return mp_screen_destroy(arg0);
}
