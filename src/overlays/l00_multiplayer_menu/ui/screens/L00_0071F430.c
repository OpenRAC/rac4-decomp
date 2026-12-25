#include "common.h"
#include "names/levels.h"

extern u8 D_004BA7E8[];
s32 mp_screen_destroy();

/* Destroys the challenges screen through the base screen destructor. */
s64 func_L00_0071F430(char * arg0) {
    *(s32 *)(arg0+88) = (s32)D_004BA7E8;
    return mp_screen_destroy(arg0);
}
