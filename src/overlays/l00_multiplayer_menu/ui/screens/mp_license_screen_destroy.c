#include "common.h"
#include "names/levels.h"

extern u8 D_004BE2E0[];
s32 mp_screen_destroy();

/* Destroys a setup screen: restores its method table and runs the base menu destructor. */
s64 mp_license_screen_destroy(char * menu) {
    *(s32 *)(menu+88) = (s32)D_004BE2E0;
    return mp_screen_destroy(menu);
}
