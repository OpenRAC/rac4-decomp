#include "common.h"
#include "names/levels.h"

extern u8 D_004BE588[];
s32 mp_screen_destroy();

/* Destroys the list popup: restores its method table and runs the base menu destructor. */
s64 func_L00_00749120(char * menu) {
    *(s32 *)(menu+88) = (s32)D_004BE588;
    return mp_screen_destroy(menu);
}
