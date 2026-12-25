#include "common.h"
#include "names/levels.h"

extern u8 D_004BC248[];
s32 mp_screen_destroy();

/* Destructor of the screen that func_L00_00730CF0 builds: restores its method table and runs the
   base screen destructor. */
s64 func_L00_00731078(char * menu) {
    *(s32 *)(menu+88) = (s32)D_004BC248;
    return mp_screen_destroy(menu);
}
