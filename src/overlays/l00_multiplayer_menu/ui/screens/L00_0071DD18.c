#include "common.h"
#include "names/levels.h"

extern u8 D_004BA588[];
s32 mp_screen_destroy();

/* Destroys the player list screen through the base screen destructor. */
s64 func_L00_0071DD18(char * arg0) {
    *(s32 *)(arg0+88) = (s32)D_004BA588;
    return mp_screen_destroy(arg0);
}
