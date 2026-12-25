#include "common.h"
#include "names/levels.h"

extern u8 D_004B9C48[];
s32 mp_screen_destroy();

/* Destroys the text entry screen through the base screen destructor. */
s64 func_L00_0071A5B8(char * arg0) {
    *(s32 *)(arg0+88) = (s32)D_004B9C48;
    return mp_screen_destroy(arg0);
}
